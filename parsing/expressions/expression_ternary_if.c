#include "expression_ternary_if.h"

expression_parsing_result_t expression_ternary_if_get_data_from(tokens_t tokens, bool is_strict) {
    if (tokens.count < 5)  // a ? b : c
        return FAILED_TO_PARSE_EXPRESSION;

    expression_ternary_if_data_t data;

    token_t *question = find_operator(tokens, operator_question, chop_direction_front);
    if (!question)
        return FAILED_TO_PARSE_EXPRESSION;

    tokens_t condition = split_by(question, &tokens);
    data.condition = parse_expression(condition, is_strict);
    if (!data.condition)
        return FAILED_TO_PARSE_EXPRESSION;

    token_t *colon = find_operator(tokens, operator_colon, chop_direction_front);
    if (!colon)
        return FAILED_TO_PARSE_EXPRESSION;

    tokens_t true_result = split_by(colon, &tokens);
    data.true_result = parse_expression(true_result, is_strict);
    if (!data.true_result) {
        free_expression(data.condition);
        return FAILED_TO_PARSE_EXPRESSION;
    }
    data.false_result = parse_expression(tokens, is_strict);
    if (!data.false_result) {
        free_expression(data.condition);
        free_expression(data.true_result);
        return FAILED_TO_PARSE_EXPRESSION;
    }

    return EXPRESSION_PARSED(.as_ternary_if, data);
}

void write_expression_ternary_if_data_from(expression_ternary_if_data_t data, char **buffer) {
    string_extend(buffer, "():");
    string_extend(buffer, "\n.condition = ");
    write_expression(data.condition, buffer);
    string_extend(buffer, "\n.true_result = ");
    write_expression(data.true_result, buffer);
    string_extend(buffer, "\n.false_result = ");
    write_expression(data.false_result, buffer);
}

void free_expression_ternary_if_data(expression_ternary_if_data_t data) {
    free_expression(data.condition);
    free_expression(data.true_result);
    free_expression(data.false_result);
}
