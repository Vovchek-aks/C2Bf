#pragma ide diagnostic ignored "modernize-use-nullptr"

#include "variables_filler.h"

void fill_variables_filler_state(variables_filler_state_t *state) {
    state->tree.parent = NULL;
    dict_alloc(state->tree.type_of);
    list_alloc(state->tree.children);
    state->node = &state->tree;

    type_t *temp_builtin_functions_type = get_type_named("void");
    dict_for(function_of_binary_operation, pair)
        dict_set_cmp(state->tree.type_of, pair.value, temp_builtin_functions_type, strcmp);
    dict_for(function_of_unary_prefix, pair)
        dict_set_cmp(state->tree.type_of, pair.value, temp_builtin_functions_type, strcmp);
    dict_for(function_of_unary_postfix, pair)
        dict_set_cmp(state->tree.type_of, pair.value, temp_builtin_functions_type, strcmp);
}

void variables_filler_push_observer(statement_t *statement, code_validation_state_t *state) {
    if (statement->kind != statement_kind_scope)
        return;

    variables_tree_t child = { .parent = state->of_variables_filler.node };
    dict_alloc(child.type_of);
    list_alloc(child.children);

    list_push(state->of_variables_filler.node->children, child);
    state->of_variables_filler.node = &list_last(state->of_variables_filler.node->children);
}

void variables_filler_pull_observer(statement_t *statement, code_validation_state_t *state) {
    if (statement->kind == statement_kind_scope) {
        state->of_variables_filler.node = state->of_variables_filler.node->parent;
        return;
    }

    if (statement->kind != statement_kind_variable_declaration)
        return;

    statement_variable_declaration_data_t data = statement->data.as_variable_declaration;
    dict_set_cmp(state->of_variables_filler.node->type_of, data.name->name, get_type_from_parsed(data.type), strcmp);
}

type_t *get_variable_type(char *name, variables_tree_t *variables_tree) {
    variables_tree_t *scope = variables_tree;
    while (scope) {
        type_t *type = dict_get_cmp(scope->type_of, name, NULL, strcmp);
        if (type)
            return type;
        scope = scope->parent;
    }
    return NULL;
}
