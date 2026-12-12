#pragma ide diagnostic ignored "modernize-use-nullptr"

void fill_return_type_validator_state(return_type_validator_state_t *state) {
    state->current_function_return_type = NULL;
}

void return_type_function_push_observer(function_t *function, code_validation_state_t *state) {
    state->of_return_type.current_function_return_type = get_type_from_parsed(function->type);
}

void return_type_statement_push_observer(statement_t *statement, code_validation_state_t *state) {
    if (statement->kind != statement_kind_return)
        return;

    type_t *type = get_type_of(statement->data.as_return.value, &state->of_variables_filler.tree);
    if (!is_able_to_assign(state->of_return_type.current_function_return_type, type))
        display_validation_error(statement->data.as_return.value, "Incorrect return type.");
}
