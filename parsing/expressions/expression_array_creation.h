#include "../../tokenization/tokenization.h"
#include "expressions.h"

#ifndef EXPRESSION_ARRAY_CREATION
#define EXPRESSION_ARRAY_CREATION

#define EXPRESSION_ARRAY_CREATION_NAME "ArrayCreation"

expression_parsing_result_t expression_array_creation_get_data_from(tokens_t tokens, bool is_strict);

void write_expression_array_creation_data_from(expression_array_creation_data_t data, char **buffer);

void free_expression_array_creation_data(expression_array_creation_data_t data);

#endif
