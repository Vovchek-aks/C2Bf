#pragma ide diagnostic ignored "modernize-use-nullptr"

#define ASSIGNMENT_TYPES_SIMPLE_CHECK()                                                                                \
    if (statement->kind != statement_kind_assignment)                                                                  \
        return;                                                                                                        \
    type_t *left = get_type_of(statement->data.as_assignment.left, state->of_variables_filler.node);                   \
    if (!left)                                                                                                         \
        display_validation_error(statement->data.as_assignment.left, "Cannot identify type.");                         \
    type_t *right = get_type_of(statement->data.as_assignment.right, state->of_variables_filler.node);                 \
    if (!right)                                                                                                        \
        display_validation_error(statement->data.as_assignment.right, "Cannot identify type.");                        \
    if (!is_able_to_assign(left, right))                                                                               \
        display_validation_error(statement, "Incompatible types.")

void before_ast_simplification_assignment_types_checker_pull_observer(statement_t *statement,
                                                                      code_validation_state_t *state) {
    ASSIGNMENT_TYPES_SIMPLE_CHECK();
}

void after_ast_simplification_assignment_types_checker_pull_observer(statement_t *statement,
                                                                     code_validation_state_t *state) {
    ASSIGNMENT_TYPES_SIMPLE_CHECK();

    if (left->kind == type_kind_array && left->bytes == 0)
        display_validation_error(statement->data.as_assignment.left, "Cannot infer array size.");

    if (right->kind == type_kind_array && right->bytes == 0)
        display_validation_error(statement->data.as_assignment.right, "Cannot infer array size.");
}

#define DECLARATION_TYPES_SIMPLE_CHECK()                                                                               \
    if (statement->kind != statement_kind_variable_declaration)                                                        \
        return;                                                                                                        \
    if (!statement->data.as_variable_declaration.value)                                                                \
        return;                                                                                                        \
    type_t *left = get_type_from_parsed(statement->data.as_variable_declaration.type);                                 \
    if (!left)                                                                                                         \
        display_validation_error(statement, "Cannot identify type.");                                                  \
    type_t *right = get_type_of(statement->data.as_variable_declaration.value, state->of_variables_filler.node);       \
    if (!right)                                                                                                        \
        display_validation_error(statement->data.as_variable_declaration.value, "Cannot identify type.");              \
    if (!is_able_to_assign(left, right))                                                                               \
        display_validation_error(statement, "Incompatible types.")                                                     \

void before_ast_simplification_declaration_types_checker_pull_observer(statement_t *statement,
                                                                       code_validation_state_t *state) {
    DECLARATION_TYPES_SIMPLE_CHECK();
}

void after_ast_simplification_declaration_types_checker_pull_observer(statement_t *statement,
                                                                      code_validation_state_t *state) {
    DECLARATION_TYPES_SIMPLE_CHECK();

    if (left->kind == type_kind_array && left->bytes == 0)
        display_validation_error(statement, "Cannot infer array size.");

    if (right->kind == type_kind_array && right->bytes == 0)
        display_validation_error(statement->data.as_variable_declaration.value, "Cannot infer array size.");
}
