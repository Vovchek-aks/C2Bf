void indexing_expression_push_observer(expression_t *expression, code_validation_state_t *state) {
    if (expression->kind != expression_kind_indexing)
        return;

    expression_indexing_data_t data = expression->data.as_indexing;

    if (get_type_of(data.array, &state->of_variables_filler.tree)->kind != type_kind_array) {
        display_validation_error(data.array, "Only arrays can be indexed.");
        return;
    }

    if (get_type_of(data.index, &state->of_variables_filler.tree)->kind != type_kind_int) {
        display_validation_error(data.index, "Index must be an integer.");
        return;
    }
}