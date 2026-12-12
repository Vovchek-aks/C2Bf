#include "code_validation.h"
#include "cycle_flow_validator.c"
#include "variable_validators/declarations_and_assignments_types_checker.c"
#include "variable_validators/variables_filler.c"
#include "variable_validators/variables_usage_after_declaration_validation.c"
#include "indexing_validation.c"
#include "return_type_validation.c"
#pragma ide diagnostic ignored "misc-no-recursion"

typedef void (*statement_observer_t)(statement_t *statement, code_validation_state_t *state);
typedef LIST(statement_observer_t) statement_observers_t;
typedef void (*expression_observer_t)(expression_t *expression, code_validation_state_t *state);
typedef LIST(expression_observer_t) expression_observers_t;

LIST(statement_observers_t) statement_observers;
LIST(expression_observers_t) expression_observers;

DICT(code_validation_stage_t, statement_observers_t *) statement_push_observers;
DICT(code_validation_stage_t, statement_observers_t *) statement_pull_observers;
DICT(code_validation_stage_t, expression_observers_t *) expression_push_observers;
DICT(code_validation_stage_t, expression_observers_t *) expression_pull_observers;

#define add_stage_observer(stage, method, node_type)                                                                   \
    list_push(CONCAT(node_type, _observers),                                                                           \
              (CONCAT(node_type, _observers_t)) {});                                                                   \
    CONCAT(node_type, _observers_t) *                                                                                  \
    CONCAT(stage,  CONCAT(_, CONCAT(node_type, CONCAT(_, CONCAT(method, _observers))))) =                              \
           &list_last(CONCAT(node_type, _observers));                                                                  \
    list_alloc(*CONCAT(stage,  CONCAT(_, CONCAT(node_type, CONCAT(_, CONCAT(method, _observers))))));                  \
    dict_set(CONCAT(node_type, CONCAT(_, CONCAT(method, _observers))), CONCAT(code_validation_stage_, stage),          \
             CONCAT(stage,  CONCAT(_, CONCAT(node_type, CONCAT(_, CONCAT(method, _observers))))))

void init_program_validation() {
    list_alloc(statement_observers);
    list_alloc(expression_observers);

    dict_alloc(statement_push_observers);
    dict_alloc(statement_pull_observers);
    dict_alloc(expression_push_observers);
    dict_alloc(expression_pull_observers);

    add_stage_observer(before_ast_simplification, push, statement);
    add_stage_observer(before_ast_simplification, pull, statement);
    add_stage_observer(before_ast_simplification, push, expression);
    add_stage_observer(before_ast_simplification, pull, expression);

    add_stage_observer(after_ast_simplification, push, statement);
    add_stage_observer(after_ast_simplification, pull, statement);
    add_stage_observer(after_ast_simplification, push, expression);
    add_stage_observer(after_ast_simplification, pull, expression);

    init_cycle_flow_validator();
    list_push(*before_ast_simplification_statement_push_observers, cycle_flow_push_statement_observer);
    list_push(*before_ast_simplification_statement_pull_observers, cycle_flow_pull_statement_observer);
    list_push(*after_ast_simplification_statement_push_observers, cycle_flow_push_statement_observer);
    list_push(*after_ast_simplification_statement_pull_observers, cycle_flow_pull_statement_observer);

    list_push(*before_ast_simplification_statement_push_observers, variables_filler_push_observer);
    list_push(*before_ast_simplification_statement_pull_observers, variables_filler_pull_observer);
    list_push(*after_ast_simplification_statement_push_observers, variables_filler_push_observer);
    list_push(*after_ast_simplification_statement_pull_observers, variables_filler_pull_observer);

    list_push(*before_ast_simplification_expression_push_observers, indexing_expression_push_observer);
    list_push(*after_ast_simplification_expression_push_observers, indexing_expression_push_observer);

    list_push(*before_ast_simplification_statement_push_observers, return_type_statement_push_observer);
    list_push(*after_ast_simplification_statement_push_observers, return_type_statement_push_observer);

    list_push(*before_ast_simplification_expression_push_observers,
              variables_usage_after_declaration_expression_push_observer);
    list_push(*before_ast_simplification_statement_push_observers,
              variables_usage_after_declaration_statement_push_observer);
    list_push(*after_ast_simplification_expression_push_observers,
              variables_usage_after_declaration_expression_push_observer);
    list_push(*after_ast_simplification_statement_push_observers,
              variables_usage_after_declaration_statement_push_observer);

    list_push(*before_ast_simplification_statement_pull_observers,
              before_ast_simplification_assignment_types_checker_pull_observer);
    list_push(*before_ast_simplification_statement_pull_observers,
              before_ast_simplification_declaration_types_checker_pull_observer);
    list_push(*after_ast_simplification_statement_pull_observers,
              after_ast_simplification_assignment_types_checker_pull_observer);
    list_push(*after_ast_simplification_statement_pull_observers,
              after_ast_simplification_declaration_types_checker_pull_observer);
}

static void try_process_expression(expression_t *expression, code_validation_state_t *state);

static void try_process_statement(statement_t *statement, code_validation_state_t *state) {
    if (!statement)
        return;

    statement_observers_t push_observers = *dict_get_no_default(statement_push_observers, state->stage);
    list_for(push_observers, observe)
        observe(statement, state);

    switch (statement->kind) {
        case statement_kind_scope:
            list_for(statement->data.as_scope.statements, inner_statement)
                try_process_statement(inner_statement, state);
            break;
        case statement_kind_if:
            try_process_expression(statement->data.as_if.condition, state);
            try_process_statement(statement->data.as_if.true_branch, state);
            try_process_statement(statement->data.as_if.false_branch, state);
            break;
        case statement_kind_while:
        case statement_kind_do_while:
            try_process_expression(statement->data.as_while.condition, state);
            try_process_statement(statement->data.as_while.body, state);
            break;
        case statement_kind_for:
            try_process_statement(statement->data.as_for.before_first, state);
            try_process_expression(statement->data.as_for.condition, state);
            try_process_statement(statement->data.as_for.body, state);
            try_process_statement(statement->data.as_for.after_each, state);
            break;
        case statement_kind_variable_declaration:
            try_process_expression(statement->data.as_variable_declaration.value, state);
            break;
        case statement_kind_assignment:
            try_process_expression(statement->data.as_assignment.left, state);
            try_process_expression(statement->data.as_assignment.right, state);
            break;
        default:
            break;
    }

    statement_observers_t pull_observers = *dict_get_no_default(statement_pull_observers, state->stage);
    list_for(pull_observers, observe)
        observe(statement, state);
}

static void try_process_expression(expression_t *expression, code_validation_state_t *state) {
    if (!expression)
        return;

    expression_observers_t push_observers = *dict_get_no_default(expression_push_observers, state->stage);
    list_for(push_observers, observe)
        observe(expression, state);

    switch (expression->kind) {
        case expression_kind_indexing:
            try_process_expression(expression->data.as_indexing.array, state);
            try_process_expression(expression->data.as_indexing.index, state);
            break;
        case expression_kind_function_call:
            try_process_expression(expression->data.as_function_call.function, state);
            list_for(expression->data.as_function_call.arguments, argument)
                try_process_expression(argument, state);
            break;
        case expression_kind_element_access:
            try_process_expression(expression->data.as_element_access.source, state);
            break;
        default:
            break;
    }

    expression_observers_t pull_observers = *dict_get_no_default(expression_pull_observers, state->stage);
    list_for(pull_observers, observe)
        observe(expression, state);
}

static void fill_state(code_validation_state_t *state) {
    fill_cycle_flow_validator_state(&state->of_cycle_flow);
    fill_variables_filler_state(&state->of_variables_filler);
    fill_return_type_validator_state(&state->of_return_type);
}

void validate_program(program_t *program) {
    code_validation_state_t state;

    fill_state(&state);
    state.stage = code_validation_stage_before_ast_simplification;
    return_type_function_push_observer(program->main, &state);
    try_process_statement(program->main->body, &state);

//    ...

    fill_state(&state);
    state.stage = code_validation_stage_after_ast_simplification;
    return_type_function_push_observer(program->main, &state);
    try_process_statement(program->main->body, &state);
}