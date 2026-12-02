static type_t *current_function_return_type;

void return_type_function_push_observer(function_t *function) {
    current_function_return_type = get_type_from_parsed(function->type);
}

void return_type_statement_push_observer(statement_t *statement) {
    if (statement->kind != statement_kind_return)
        return;

    type_t *type = get_type_of(statement->data.as_return.value);
    if (!is_able_to_assign(current_function_return_type, type))
        display_validation_error(statement->data.as_return.value, "Incorrect return type.");
}
