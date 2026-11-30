#include "expressions.h"
#include "expression_name.h"
#include "../parser_tokens_separator.h"
#include "stdio.h"
#include "expression_name.c"
#include "expression_literal.c"
#include "expression_element_access.c"
#include "expression_indexing.c"
#include "expression_type_conversion.c"
#include "expression_function_call.c"
#include "expression_unary_operation.c"
#include "expression_binary_operation.c"
#include "expression_array_creation.c"
#include "expression_ternary_if.c"
#include "../tokens_operations.c"
#pragma ide diagnostic ignored "bugprone-sizeof-expression"
#pragma ide diagnostic ignored "modernize-use-nullptr"

static expression_parsers_t expression_parsers;

#define expression_parsers_set(kind_to_set, parser_to_set) do {                                                        \
    typeof(*expression_parsers.data) element = { kind_to_set, parser_to_set };                                         \
    list_push(expression_parsers, element);                                                                            \
} while(0)

void init_expressions_parsing(void) {
    list_alloc(expression_parsers);
    expression_parsers_set(expression_kind_name, expression_name_get_data_from);
    expression_parsers_set(expression_kind_literal, expression_literal_get_data_from);
    expression_parsers_set(expression_kind_element_access, expression_element_access_get_data_from);
    expression_parsers_set(expression_kind_indexing, expression_indexing_get_data_from);
    expression_parsers_set(expression_kind_function_call, expression_function_call_get_data_from);
    expression_parsers_set(expression_kind_type_conversion, expression_type_conversion_get_data_from);
    expression_parsers_set(expression_kind_array_creation, expression_array_creation_get_data_from);
    expression_parsers_set(expression_kind_ternary_if, expression_ternary_if_get_data_from);
    expression_parsers_set(expression_kind_function_call, expression_binary_operation_get_data_from);
    expression_parsers_set(expression_kind_function_call, expression_unary_prefix_operation_get_data_from);
    expression_parsers_set(expression_kind_function_call, expression_unary_postfix_operation_get_data_from);

    init_expression_unary_operation_parsing();
    init_expression_binary_operation_parsing();
}

static void strip_brackets(tokens_t *tokens) {
    tokens_t stripped = *tokens;
    while (stripped.count > 1) {
        if (!chop_operator(&stripped, operator_open_round, chop_direction_front))
            break;

        if (!chop_operator(&stripped, operator_close_round, chop_direction_back))
            break;

        *tokens = stripped;
    }
}

expression_t *parse_expression(tokens_t tokens, bool is_strict) {
    assert(tokens.capacity == 0);

    strip_brackets(&tokens);
    list_for(expression_parsers, parser) {
        expression_parsing_result_t result = parser.parse(tokens, is_strict);
        if (result.status == expression_parsing_result_fail)
            continue;

        expression_t *expression = malloc(sizeof(expression_t));
        expression->tokens = tokens;
        expression->kind = parser.kind;
        expression->data = result.data;

        return expression;
    }
    if (!is_strict)
        return NULL;

    display_parsing_error(tokens, "Cannot identify expression.");
}

PARSER_TOKENS_SEPARATOR(parse_expressions_separated_by, expressions_t, operator_t, find_operator,
                        parse_expression, "Cannot divide by expressions.")

static char *str_expression_name(expression_t *expression) {
    switch (expression->kind) {
        case expression_kind_name:
            return EXPRESSION_NAME_NAME;
        case expression_kind_literal:
            return EXPRESSION_LITERAL_NAME;
        case expression_kind_element_access:
            return EXPRESSION_ELEMENT_ACCESS_NAME;
        case expression_kind_indexing:
            return EXPRESSION_INDEXING_NAME;
        case expression_kind_function_call:
            return EXPRESSION_FUNCTION_CALL_NAME;
        case expression_kind_type_conversion:
            return EXPRESSION_TYPE_CONVERSION_NAME;
        case expression_kind_array_creation:
            return EXPRESSION_ARRAY_CREATION_NAME;
        case expression_kind_ternary_if:
            return EXPRESSION_TERNARY_IF_NAME;
        default:
            assert(false);
    }
}

static void write_expression_data(expression_t *expression, char **buffer) {
    switch (expression->kind) {
        case expression_kind_name:
            return write_expression_name_data_from(expression->data.as_name, buffer);
        case expression_kind_literal:
            return write_expression_literal_data_from(expression->data.as_literal, buffer);
        case expression_kind_element_access:
            return write_expression_element_access_data_from(expression->data.as_element_access, buffer);
        case expression_kind_indexing:
            return write_expression_indexing_data_from(expression->data.as_indexing, buffer);
        case expression_kind_function_call:
            return write_expression_function_call_data_from(expression->data.as_function_call, buffer);
        case expression_kind_type_conversion:
            return write_expression_type_conversion_data_from(expression->data.as_type_conversion, buffer);
        case expression_kind_array_creation:
            return write_expression_array_creation_data_from(expression->data.as_array_creation, buffer);
        case expression_kind_ternary_if:
            return write_expression_ternary_if_data_from(expression->data.as_ternary_if, buffer);
        default:
            assert(false);
    }
}

void adjust_level(char *line, char **buffer) {
    string_for(line, alpha) {
        string_append(buffer, alpha);
        if (alpha == '\n')
            string_extend(buffer, ".   ");
    }
}

static char expression_print_buffer[EXPRESSION_PRINTING_MAX_LENGTH] = {};

void print_expression(expression_t *expression) {
    char *line_end = expression_print_buffer;
    write_expression(expression, &line_end);

    printf("%s\n", expression_print_buffer);
    memset(expression_print_buffer, 0, EXPRESSION_PRINTING_MAX_LENGTH);
}

void write_expression(expression_t *expression, char **buffer) {
    char *line = malloc(EXPRESSION_PRINTING_MAX_LENGTH);
    memset(line, 0, EXPRESSION_PRINTING_MAX_LENGTH);
    char *line_end = line;

    string_extend(&line_end, str_expression_name(expression));
    write_expression_data(expression, &line_end);

    adjust_level(line, buffer);
    free(line);
}

void free_expression(expression_t *expression) {
    switch (expression->kind) {
        case expression_kind_name:
            free_expression_name_data(expression->data.as_name);
            break;
        case expression_kind_literal:
            free_expression_literal_data(expression->data.as_literal);
            break;
        case expression_kind_element_access:
            free_expression_element_access_data(expression->data.as_element_access);
            break;
        case expression_kind_indexing:
            free_expression_indexing_data(expression->data.as_indexing);
            break;
        case expression_kind_function_call:
            free_expression_function_call_data(expression->data.as_function_call);
            break;
        case expression_kind_type_conversion:
            free_expression_type_conversion_data(expression->data.as_type_conversion);
            break;
        case expression_kind_array_creation:
            free_expression_array_creation_data(expression->data.as_array_creation);
            break;
        case expression_kind_ternary_if:
            free_expression_ternary_if_data(expression->data.as_ternary_if);
            break;
        default:
            assert(false);
    }

    free(expression);
}

void free_expressions(expressions_t expressions) {
    list_for(expressions, expression)
        free_expression(expression);

    list_free(expressions);
}
