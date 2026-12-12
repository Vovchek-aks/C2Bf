void variables_usage_after_declaration_expression_push_observer(expression_t *expression,
                                                                code_validation_state_t *state) {
    if (expression->kind != expression_kind_name)
        return;

    if (get_variable_type(expression->data.as_name.token->name, &state->of_variables_filler.tree))
        return;

    display_validation_error(expression, "Variable was not declared.");
}

void variables_usage_after_declaration_statement_push_observer(statement_t *statement,
                                                               code_validation_state_t *state) {
    if (statement->kind != statement_kind_variable_declaration)
        return;

    if (get_variable_type(statement->data.as_variable_declaration.name->name, &state->of_variables_filler.tree))
        display_validation_error(statement, "Variable has been already declared above.");

    if (get_type_named(statement->data.as_variable_declaration.name->name))
        display_validation_error(statement, "Type cannot be a variable name.");
}