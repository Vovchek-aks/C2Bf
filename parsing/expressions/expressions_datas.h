#ifndef EXPRESSIONS_DATAS
#define EXPRESSIONS_DATAS

#include "../../tokenization/tokenization.h"
#include "../types/parsed_types.h"

#ifndef EXPRESSION_T
#define EXPRESSION_T
typedef struct expression expression_t;
#endif

typedef LIST(expression_t *) expressions_t;

typedef struct {
    token_name_data_t *token;
} expression_name_data_t;

typedef struct {
    token_literal_data_t *token;
} expression_literal_data_t;

typedef struct {
    expression_t *source;
    token_name_data_t *element;
} expression_element_access_data_t;

typedef struct {
    expression_t *array;
    expression_t *index;
} expression_indexing_data_t;

typedef struct {
    parsed_type_t *type;
    expression_t *expression;
} expression_type_conversion_data_t;

typedef struct {
    expression_t *function;
    expressions_t arguments;
} expression_function_call_data_t;

typedef struct {
    expressions_t elements;
} expression_array_creation_data_t;

typedef struct {
    expression_t *condition;
    expression_t *true_result;
    expression_t *false_result;
} expression_ternary_if_data_t;

typedef union {
    expression_name_data_t as_name;
    expression_literal_data_t as_literal;
    expression_element_access_data_t as_element_access;
    expression_indexing_data_t as_indexing;
    expression_type_conversion_data_t as_type_conversion;
    expression_function_call_data_t as_function_call;
    expression_array_creation_data_t as_array_creation;
    expression_ternary_if_data_t as_ternary_if;
} expression_data_t;

typedef enum {
    expression_parsing_result_fail,
    expression_parsing_result_success,
} expression_parsing_result_status_t;

#define FAILED_TO_PARSE_EXPRESSION (expression_parsing_result_t) {                                                     \
    .status = expression_parsing_result_fail                                                                           \
}

#define EXPRESSION_PARSED(field_name, field_data) (expression_parsing_result_t) {                                      \
    .status = expression_parsing_result_success,                                                                       \
    .data = {                                                                                                          \
        field_name = field_data                                                                                        \
    }                                                                                                                  \
}

typedef struct {
    expression_parsing_result_status_t status;
    expression_data_t data;
} expression_parsing_result_t;

typedef expression_parsing_result_t (*expression_parser_t)(tokens_t tokens, bool is_strict);

#endif