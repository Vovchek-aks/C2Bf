#ifndef CODE_VALIDATION
#define CODE_VALIDATION

#include "../parsing/parsing.h"

struct variables_tree {
    struct variables_tree *parent;
    LIST(struct variables_tree) children;
    DICT(char *, type_t *) type_of;
};
typedef struct variables_tree variables_tree_t;

typedef struct {
    variables_tree_t tree;
    variables_tree_t *node;
} variables_filler_state_t;

typedef struct {
    size_t deepness;
} cycle_flow_validator_state_t;

typedef struct {
    type_t *current_function_return_type;
} return_type_validator_state_t;

typedef struct {
    cycle_flow_validator_state_t of_cycle_flow;
    variables_filler_state_t of_variables_filler;
    return_type_validator_state_t of_return_type;
} code_validation_state_t;

void init_program_validation();

void validate_program(program_t *program);

#endif
