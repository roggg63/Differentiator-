#include <stdio.h>
#include <assert.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>

//#define d(tree) \
//    difirentiate_tree(cur_node, dif_var, dif_root)
//
//#define c(tree) \
//    copy_nodes(cur_node)
//
//#define L \
//    cur_node->left
//
//#define R \
//    cur_node->right
//
//#define ADD_(left_son, right_son)             \
//    node_t* new_node = create_char_node('+'); \
//    new_node->type = type_oper;               \
//    set_node_left(new_node, left_son);        \
//    set_node_right(new_node, right_son);

typedef enum {
    TYPE_CHAR,
    TYPE_INT,
    TYPE_STRING,
    TYPE_DOUBLE
} data_type_t;

enum types {
    type_oper = 1,
    type_var = 2,
    type_num = 3
};

enum operations {
    oper_add = 1,
    oper_div = 2,
    oper_mul = 3,
    oper_sub = 4,
    oper_pow = 5,
    oper_sin = 6,
    oper_cos = 7,
    oper_sh = 8,
    oper_ch = 9,
    oper_log = 10
};

//const char* operations_data[oper_exp] = {"+", "/", "*", "-", "^", "sin", "cos", "log", "exp"};

struct node_t {
    int type;
    data_type_t data_type;
    union {
        char char_value;
        int int_value;
        double double_value;
        const char* string_value;
    } value;
    node_t* father;
    node_t* left;
    node_t* right;
};

const static int POIZON = -1;
const static int ASCII_X = 120;
const static int ASCII_Y = 121;
const static int ASCII_0 = 48;
const static int ASCII_9 = 57;
const static int ASCII_e = 101;
const static int X_INDEX = 0;
const static int Y_INDEX = 1;
const static int LEFT = 1;
const static int RIGHT = 2;


long check_size(FILE* file);
char* scanning(char* big_string);
node_t* translate_data(char** big_string, node_t** root, int* count_var);
node_t* create_char_node(char param);
node_t* create_int_node(int param);
node_t* create_string_node(const char* param);
node_t* create_double_node(double param);
void skip_spaces(char** pozition);
void initialize_files();
void graphic_dump(const node_t* node, int rank, const char* done_command, const char* buffer, ...);
void graphic_dump_node(const node_t* node, int rank, FILE* file);
void print_nodes_file(const node_t* node, FILE* data_file);
node_t* check_string_type(const char* string, int* count_var);
FILE* write_data(const node_t* node);
void get_variable(int* var_data, int index);
void get_variables(int* var_data, int count_var);
double calculate_tree_with_var(node_t* cur_node, int* var_data);
double calculate_tree(node_t* cur_node);
int free_all(node_t* node);
node_t* copy_nodes(node_t* cur_node);
node_t* difirentiate_tree(node_t* cur_node, char dif_var, node_t** dif_root);
int check_variables_in_tree(node_t* cur_node);
void set_node_left(node_t* father_node, node_t* left_node);
void set_node_right(node_t* father_node, node_t* right_node);
FILE* start_latex_doc();
void add_to_latex(node_t* cur_node, FILE* latex_file, const char* string);
void latex_dump_node(node_t* cur_node, FILE* file, int* node_number);
void close_latex_file(FILE* latex_file);
int check_tree_has_subtree(node_t* cur_node);
int check_node_was_left_or_right(node_t* father, node_t* cur_node);
node_t* oper_simplification_of_tree(node_t* cur_node, int* change_flag);
node_t* num_simplification_of_tree(node_t* cur_node, int* change_flag);
node_t* tree_simplification(node_t* cur_node);
void add_graphic_to_latex(node_t* cur_node, node_t* node, FILE* file, double x_from, double x_to, double y_from, double y_to);
node_t* make_mcloren(node_t* cur_node);

node_t* get_g(const char** s);
node_t* get_n(const char** s);
node_t* get_e(const char** s);
node_t* get_p(const char** s);
node_t* get_t(const char** s);
node_t* get_v(const char** s);
node_t* get_w(const char** s);
node_t* get_r(const char** s);

node_t* dif_add(node_t* cur_node, char dif_var, node_t** dif_root);
node_t* dif_sub(node_t* cur_node, char dif_var, node_t** dif_root);
node_t* dif_mul(node_t* cur_node, char dif_var, node_t** dif_root);
node_t* dif_div(node_t* cur_node, char dif_var, node_t** dif_root);
node_t* dif_pow(node_t* cur_node, char dif_var, node_t** dif_root);
node_t* dif_sin(node_t* cur_node, char dif_var, node_t** dif_root);
node_t* dif_cos(node_t* cur_node, char dif_var, node_t** dif_root);
node_t* dif_sh(node_t* cur_node, char dif_var, node_t** dif_root);
node_t* dif_ch(node_t* cur_node, char dif_var, node_t** dif_root);
node_t* dif_log(node_t* cur_node, char dif_var, node_t** dif_root);

struct operation {
    int name;
    data_type_t data_type;
    union {
        char char_value;
        const char* string_value;
    } value;
    node_t* (*func)(node_t* cur_node, char dif_var, node_t** dif_root);
};

operation data_operations[] = {{.name = POIZON,      .value.string_value = "wrong 0-command"},
                               {.name = oper_add,    .value.char_value = '+',        .func = dif_add,   .data_type = TYPE_CHAR},
                               {.name = oper_div,    .value.char_value = '/',        .func = dif_div,   .data_type = TYPE_CHAR},
                               {.name = oper_mul,    .value.char_value = '*',        .func = dif_mul,   .data_type = TYPE_CHAR},
                               {.name = oper_sub,    .value.char_value = '-',        .func = dif_sub,   .data_type = TYPE_CHAR},
                               {.name = oper_pow,    .value.char_value = '^',        .func = dif_pow,   .data_type = TYPE_CHAR},
                               {.name = oper_sin,    .value.string_value = "sin",    .func = dif_sin,   .data_type = TYPE_STRING},
                               {.name = oper_cos,    .value.string_value = "cos",    .func = dif_cos,   .data_type = TYPE_STRING},
                               {.name = oper_sh,     .value.string_value = "sh",     .func = dif_sh,    .data_type = TYPE_STRING},
                               {.name = oper_ch,     .value.string_value = "ch",     .func = dif_ch,    .data_type = TYPE_STRING},
                               {.name = oper_log,    .value.string_value = "log",    .func = dif_log,   .data_type = TYPE_STRING},
};

node_t* dif_add(node_t* cur_node, char dif_var, node_t** dif_root) {

    node_t* new_node = create_char_node('+');
    new_node->type = type_oper;

    if (*dif_root == NULL) {
        *dif_root = new_node;
        new_node->father = *dif_root;
    }

    set_node_left(new_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
    set_node_right(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));

    return new_node;
}
node_t* dif_sub(node_t* cur_node, char dif_var, node_t** dif_root) {
    node_t* new_node = create_char_node('-');
    new_node->type = type_oper;

    if (*dif_root == NULL) {
        *dif_root = new_node;
        new_node->father = *dif_root;
    }

    set_node_left(new_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
    set_node_right(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));

    return new_node;
}

node_t* dif_mul(node_t* cur_node, char dif_var, node_t** dif_root) {
    node_t* new_node = create_char_node('+');

    if (*dif_root == NULL) {
        *dif_root = new_node;
        new_node->father = *dif_root;
    }

    new_node->type = type_oper;

    node_t* new_left_node = create_char_node('*');
    new_left_node->type = type_oper;

    node_t* new_right_node = create_char_node('*');
    new_right_node->type = type_oper;

    set_node_left(new_left_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
    set_node_right(new_left_node, copy_nodes(cur_node->right));

    set_node_left(new_right_node, copy_nodes(cur_node->left));
    set_node_right(new_right_node, difirentiate_tree(cur_node->right, dif_var, dif_root));

    set_node_left(new_node, new_left_node);
    set_node_right(new_node, new_right_node);

    return new_node;
}

node_t* dif_div(node_t* cur_node, char dif_var, node_t** dif_root) {
    node_t* new_node = create_char_node('/');
    if (*dif_root == NULL) {
        *dif_root = new_node;
        new_node->father = *dif_root;
    }
    new_node->type = type_oper;

    node_t* node_mul_1 = create_char_node('*');
    node_mul_1->type = type_oper;

    set_node_left(node_mul_1, difirentiate_tree(cur_node->left, dif_var, dif_root));
    set_node_right(node_mul_1, copy_nodes(cur_node->right));

    node_t* node_mul_2 = create_char_node('*');
    node_mul_2->type = type_oper;

    set_node_left(node_mul_2, difirentiate_tree(cur_node->right, dif_var, dif_root));
    set_node_right(node_mul_2, copy_nodes(cur_node->left));

    node_t* node_minus = create_char_node('-');
    node_minus->type = type_oper;

    set_node_left(node_minus, node_mul_1);
    set_node_right(node_minus, node_mul_2);

    node_t* node_pow = create_char_node('^');
    node_pow->type = type_oper;

    node_t* node_2 = create_double_node(2);
    node_2->type = type_num;

    set_node_left(node_pow, copy_nodes(cur_node->right));
    set_node_right(node_pow, node_2);

    set_node_left(new_node, node_minus);
    set_node_right(new_node, node_pow);

    return new_node;
}

node_t* dif_pow(node_t* cur_node, char dif_var, node_t** dif_root) {
    int check_var_left = check_variables_in_tree(cur_node->left);
    int check_var_right = check_variables_in_tree(cur_node->right);

    node_t* new_node = NULL;

    if (check_var_left == 1 && check_var_right == 0) {
        new_node = create_char_node('*');
        if (*dif_root == NULL) {
            *dif_root = new_node;
            new_node->father = *dif_root;
        }
        new_node->type = type_oper;

        node_t* new_node_right = create_char_node('*');
        new_node_right->type = type_oper;

        set_node_left(new_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
        set_node_right(new_node, new_node_right);

        node_t* new_right_node_right = create_char_node('^');
        new_right_node_right->type = type_oper;

        node_t* pow_node = create_char_node('-');
        pow_node->type = type_oper;

        set_node_left(pow_node, copy_nodes(cur_node->right));
        node_t* node_1 = create_double_node(1);
        node_1->type = type_num;
        set_node_right(pow_node, node_1);

        set_node_left(new_right_node_right, copy_nodes(cur_node->left));
        set_node_right(new_right_node_right, pow_node);

        set_node_left(new_node_right, copy_nodes(cur_node->right));
        set_node_right(new_node_right, new_right_node_right);
    }
    else if (check_var_left == 0 && check_var_right == 1) {
        new_node = create_char_node('*');
        if (*dif_root == NULL) {
            *dif_root = new_node;
            new_node->father = *dif_root;
        }
        new_node->type = type_oper;

        node_t* new_node_right = create_char_node('*');
        new_node_right->type = type_oper;

        set_node_left(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));
        set_node_right(new_node, new_node_right);

        node_t* new_right_node_right = create_char_node('^');
        new_right_node_right->type = type_oper;

        node_t* new_right_node_left = create_string_node("log");
        new_right_node_left->type = type_oper;

        node_t* node_e = create_char_node('e');
        node_e->type = type_num;

        set_node_left(new_right_node_left, node_e);
        set_node_right(new_right_node_left, copy_nodes(cur_node->left));

        set_node_left(new_right_node_right, copy_nodes(cur_node->left));
        set_node_right(new_right_node_right, copy_nodes(cur_node->right));

        set_node_left(new_node_right, new_right_node_right);
        set_node_right(new_node_right, new_right_node_left);

    }
    else if (check_var_left == 1 && check_var_right == 1) {
        new_node = create_char_node('*');
        if (*dif_root == NULL) {
            *dif_root = new_node;
            new_node->father = *dif_root;
        }
        new_node->type = type_oper;

        node_t* node_pow = create_char_node('^');
        node_pow->type = type_oper;

        node_t* node_sum = create_char_node('+');
        node_sum->type = type_oper;

        set_node_left(new_node, node_pow);
        set_node_right(new_node, node_sum);

        node_t* node_log = create_string_node("log");
        node_log->type = type_oper;

        node_t* node_e = create_char_node('e');
        node_e->type = type_num;

        set_node_left(node_log, node_e);
        set_node_right(node_log, copy_nodes(cur_node->left));

        node_t* node_mul_1 = create_char_node('*');
        node_mul_1->type = type_oper;

        set_node_left(node_mul_1, difirentiate_tree(cur_node->right, dif_var, dif_root));
        set_node_right(node_mul_1, node_log);

        node_t* node_mul_2 = create_char_node('*');
        node_mul_2->type = type_oper;

        node_t* node_div = create_char_node('/');
        node_div->type = type_oper;

        set_node_left(node_mul_2, copy_nodes(cur_node->right));
        set_node_right(node_mul_2, node_div);

        set_node_left(node_div, difirentiate_tree(cur_node->left, dif_var, dif_root));
        set_node_right(node_div, copy_nodes(cur_node->left));

        set_node_left(node_sum, node_mul_1);
        set_node_right(node_sum, node_mul_2);

        set_node_left(node_pow, copy_nodes(cur_node->left));
        set_node_right(node_pow, copy_nodes(cur_node->right));
    }

    return new_node;
}

node_t* dif_sin(node_t* cur_node, char dif_var, node_t** dif_root) {
    node_t* new_node = create_char_node('*');
    if (*dif_root == NULL) {
        *dif_root = new_node;
        new_node->father = *dif_root;
    }
    new_node->type = type_oper;

    node_t* new_node_right = create_string_node("cos");
    new_node_right->type = type_oper;

    if (cur_node->left != NULL) {
        set_node_right(new_node_right, copy_nodes(cur_node->left));
        set_node_left(new_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
    }

    else if (cur_node->right != NULL) {
        set_node_right(new_node_right, copy_nodes(cur_node->right));
        set_node_left(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));
    }
    set_node_right(new_node, new_node_right);
    return new_node;
}

node_t* dif_cos(node_t* cur_node, char dif_var, node_t** dif_root) {
    node_t* new_node = create_char_node('*');
    if (*dif_root == NULL) {
        *dif_root = new_node;
        new_node->father = *dif_root;
    }
    new_node->type = type_oper;

    node_t* new_node_right = create_char_node('*');
    new_node_right->type = type_oper;

    node_t* new_right_node_right = create_string_node("sin");
    new_right_node_right->type = type_oper;

    node_t* node_neg_1 = create_double_node(-1);
    node_neg_1->type = type_num;

    set_node_right(new_node_right, new_right_node_right);
    set_node_left(new_node_right, node_neg_1);

    if (cur_node->left != NULL) {
        set_node_left(new_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
        set_node_right(new_right_node_right, copy_nodes(cur_node->left));
    }

    else if (cur_node->right != NULL) {
        set_node_left(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));
        set_node_right(new_right_node_right, copy_nodes(cur_node->right));
    }

    set_node_right(new_node, new_node_right);

    return new_node;
}

node_t* dif_log(node_t* cur_node, char dif_var, node_t** dif_root) {
    node_t* new_node = create_char_node('*');
    if (*dif_root == NULL) {
        *dif_root = new_node;
        new_node->father = *dif_root;
    }
    new_node->type = type_oper;

    node_t* new_node_right = create_char_node('/');
    new_node_right->type = type_oper;

    set_node_left(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));
    set_node_right(new_node, new_node_right);

    node_t* node_1 = create_double_node(1);
    node_1->type = type_num;
    set_node_left(new_node_right, node_1);

    node_t* new_right_node_left = create_string_node("log");
    new_right_node_left->type = type_oper;

    node_t* node_e = create_char_node('e');
    node_e->type = type_num;

    set_node_left(new_right_node_left, node_e);
    set_node_right(new_right_node_left, copy_nodes(cur_node->left));

    node_t* node_mul = create_char_node('*');
    node_mul->type = type_oper;

    set_node_left(node_mul, new_right_node_left);
    set_node_right(node_mul, copy_nodes(cur_node->right));

    set_node_right(new_node_right, node_mul);

    return new_node;
}

node_t* dif_sh(node_t* cur_node, char dif_var, node_t** dif_root) {
    node_t* new_node = create_char_node('*');
    if (*dif_root == NULL) {
        *dif_root = new_node;
        new_node->father = *dif_root;
    }
    new_node->type = type_oper;

    node_t* new_node_right = create_string_node("ch");
    new_node_right->type = type_oper;

    if (cur_node->left != NULL) {
        set_node_right(new_node_right, copy_nodes(cur_node->left));
        set_node_left(new_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
    }

    else if (cur_node->right != NULL) {
        set_node_right(new_node_right, copy_nodes(cur_node->right));
        set_node_left(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));
    }
    set_node_right(new_node, new_node_right);
    return new_node;
}

node_t* dif_ch(node_t* cur_node, char dif_var, node_t** dif_root) {
    node_t* new_node = create_char_node('*');
    if (*dif_root == NULL) {
        *dif_root = new_node;
        new_node->father = *dif_root;
    }
    new_node->type = type_oper;

    node_t* new_node_right = create_string_node("sh");
    new_node_right->type = type_oper;

    if (cur_node->left != NULL) {
        set_node_right(new_node_right, copy_nodes(cur_node->left));
        set_node_left(new_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
    }

    else if (cur_node->right != NULL) {
        set_node_right(new_node_right, copy_nodes(cur_node->right));
        set_node_left(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));
    }
    set_node_right(new_node, new_node_right);
    return new_node;
}
