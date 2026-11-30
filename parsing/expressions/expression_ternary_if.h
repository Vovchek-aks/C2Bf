#include "../../tokenization/tokenization.h"
#include "expressions.h"

#ifndef EXPRESSION_TERNARY_IF
#define EXPRESSION_TERNARY_IF

#define EXPRESSION_TERNARY_IF_NAME "TernaryIf"

expression_parsing_result_t expression_ternary_if_get_data_from(tokens_t tokens, bool is_strict);

void write_expression_ternary_if_data_from(expression_ternary_if_data_t data, char **buffer);

void free_expression_ternary_if_data(expression_ternary_if_data_t data);

#endif
