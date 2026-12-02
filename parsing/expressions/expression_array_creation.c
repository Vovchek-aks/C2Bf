#include "expression_array_creation.h"
#pragma ide diagnostic ignored "bugprone-sizeof-expression"
#pragma ide diagnostic ignored "modernize-use-nullptr"

expression_parsing_result_t expression_array_creation_get_data_from(tokens_t tokens, bool is_strict) {
    if (tokens.count < 2) // {}
        return FAILED_TO_PARSE_EXPRESSION;

    if (!chop_operator(&tokens, operator_open_curly, chop_direction_front))
        return FAILED_TO_PARSE_EXPRESSION;

    if (!chop_operator(&tokens, operator_close_curly, chop_direction_back))
        return FAILED_TO_PARSE_EXPRESSION;

    expressions_t elements;
    list_sized_alloc(elements, 4);
    if (!parse_expressions_separated_by(operator_comma, tokens, &elements, is_strict, true)) {
        free_expressions(elements);
        return FAILED_TO_PARSE_EXPRESSION;
    }

    expression_array_creation_data_t data = {
            .elements = elements
    };
    return EXPRESSION_PARSED(.as_array_creation, data);
}


void write_expression_array_creation_data_from(expression_array_creation_data_t data, char **buffer) {
    *buffer += snprintf(*buffer, 20, "(elems=%llu):", data.elements.count);

    list_enumerated_for(data.elements, element, index) {
        *buffer += snprintf(*buffer, 20, "\n.element_%llu = ", index);
        write_expression(element, buffer);
    }
}

void free_expression_array_creation_data(expression_array_creation_data_t data) {
    free_expressions(data.elements);
}
