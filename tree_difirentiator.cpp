#include "tree_difirentiator.h"

long check_size(FILE* file) {
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);
    return file_size;
}

void skip_spaces(char** pozition) {
    while(isspace(**pozition)) {
        (*pozition)++;
    }
}

char* scanning(char* big_string) {
    FILE *file = fopen("tree_difirentiator_data.txt", "r");
    if(file == NULL) {
        printf("ошибка открытия файла\n");
    }

    long file_size = check_size(file);

    big_string = (char*)calloc(file_size + 1, sizeof(char));
    assert (big_string != NULL);

    size_t big_string_size = fread(big_string, 1, file_size, file);

    big_string[big_string_size] = '\0';

    fclose(file);

    return big_string;
}

node_t* create_char_node(char param) {
    node_t* new_node = (node_t*) (calloc(1, sizeof(node_t)));
    assert(new_node != NULL);

    new_node->data_type = TYPE_CHAR;
    new_node->value.char_value = param;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->father = NULL;
    new_node->type = 0;

    return new_node;
}

node_t* create_int_node(int param) {
    node_t* new_node = (node_t*) (calloc(1, sizeof(node_t)));
    assert(new_node != NULL);

    new_node->data_type = TYPE_INT;
    new_node->value.int_value = param;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->father = NULL;
    new_node->type = 0;

    return new_node;
}

node_t* create_string_node(const char* param) {
    node_t* new_node = (node_t*) (calloc(1, sizeof(node_t)));
    assert(new_node != NULL);

    new_node->data_type = TYPE_STRING;
    new_node->value.string_value = strdup(param);
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->father = NULL;
    new_node->type = 0;

    return new_node;
}

node_t* create_double_node(double param) {
    node_t* new_node = (node_t*) (calloc(1, sizeof(node_t)));
    assert(new_node != NULL);

    new_node->data_type = TYPE_DOUBLE;
    new_node->value.double_value = param;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->father = NULL;
    new_node->type = 0;

    return new_node;
}

void initialize_files() {
    FILE *file = fopen("graphic_tree_difirentiator_dump.txt", "w");
    assert(file != NULL);
    fclose(file);

    FILE *html_file = fopen("graphic_tree_difirentiator_dump.html", "w");
    assert(html_file != NULL);
    fclose(html_file);

    FILE* latex_file = fopen("latex_file.tex", "w");
    assert(latex_file != NULL);
    fclose(latex_file);
}

int free_all(node_t* node) {

    if (node != NULL) {
        if (node->left != NULL) {
            free_all(node->left);
            node->left = NULL;
        }

        if (node->right != NULL) {
            free_all(node->right);
            node->right = NULL;
        }

        if (node->data_type == TYPE_STRING && node->value.string_value != NULL) {
            free((void*)node->value.string_value);
        }

        free(node);
    }

    return 0;
}

void graphic_dump(const node_t* node, int rank, const char* done_command, const char* buffer, ...) {
    assert(node != NULL);

    FILE* file = fopen("graphic_tree_difirentiator_dump.txt", "a");
    assert(file != NULL);

    fprintf(file, "digraph 1 {\n");
    fprintf(file, "rankdir = \"TB\";\n");

    graphic_dump_node(node, 0, file);

    fprintf(file, "}\n");
    fclose(file);

    static int file_number = 1;

    char file_name[100] = "";
    snprintf(file_name, sizeof(file_name), "dot graphic_tree_difirentiator_dump.txt -T png -o difirentiator_output_%03d.png", file_number);
    system(file_name);

    FILE *html_file = fopen("graphic_tree_difirentiator_dump.html", "a");
    assert (html_file != NULL);

    va_list arg_elements;
    va_start(arg_elements, buffer);
    va_end(arg_elements);

    fprintf(html_file, "<pre>\n");
    fprintf(html_file, "<h3>%s</h3>", done_command);
    fprintf(html_file, "<h3>");
    vfprintf(html_file, buffer, arg_elements);
    fprintf(html_file, "</h3>");
    fprintf(html_file, "<img src=\"difirentiator_output_%03d.png\" alt=\"List Graph\" style=\"max-width: 100%%; height: auto;\">", file_number);
    fprintf(html_file, "\n</pre>");
    fclose(html_file);

    file_number++;

    file = fopen("graphic_tree_difirentiator_dump.txt", "w");
    assert(file != NULL);
    fclose(file);
}

void graphic_dump_node(const node_t* node, int rank, FILE* file) {
    assert(node != NULL);
    assert(file != NULL);

    if (node->type == type_var) {
        fprintf(file, "\tnode%p [shape = Mrecord; rank = %d; style = filled; fillcolor = \"#42ca11d0\"; color = \"#000000d0\"; label = \"{pointer = %p | type = VAR | value = %c | father = %p | left = %p | right = %p}\"]\n", node, rank, node, node->value.char_value, node->father, node->left, node->right);
    }
    if (node->type == type_oper) {
        if (node->data_type == TYPE_CHAR) {
            fprintf(file, "\tnode%p [shape = Mrecord; rank = %d; style = filled; fillcolor = \"#42ca11d0\"; color = \"#000000d0\"; label = \"{pointer = %p | type = OPER | value = %c | father = %p | left = %p | right = %p}\"]\n", node, rank, node, node->value.char_value, node->father, node->left, node->right);
        }
        else if (node->data_type == TYPE_STRING) {
            fprintf(file, "\tnode%p [shape = Mrecord; rank = %d; style = filled; fillcolor = \"#42ca11d0\"; color = \"#000000d0\"; label = \"{pointer = %p | type = OPER | value = %s | father = %p | left = %p | right = %p}\"]\n", node, rank, node, node->value.string_value, node->father, node->left, node->right);
        }
    }
    if (node->type == type_num) {
        if (node->data_type == TYPE_INT) {
            fprintf(file, "\tnode%p [shape = Mrecord; rank = %d; style = filled; fillcolor = \"#42ca11d0\"; color = \"#000000d0\"; label = \"{pointer = %p | type = NUM | value = %d | father = %p | left = %p | right = %p}\"]\n", node, rank, node, node->value.int_value, node->father, node->left, node->right);
        }
        else if (node->data_type == TYPE_DOUBLE) {
            fprintf(file, "\tnode%p [shape = Mrecord; rank = %d; style = filled; fillcolor = \"#42ca11d0\"; color = \"#000000d0\"; label = \"{pointer = %p | type = NUM | value = %lg | father = %p | left = %p | right = %p}\"]\n", node, rank, node, node->value.double_value, node->father, node->left, node->right);
        }
        else if (node->data_type == TYPE_CHAR) {
            fprintf(file, "\tnode%p [shape = Mrecord; rank = %d; style = filled; fillcolor = \"#42ca11d0\"; color = \"#000000d0\"; label = \"{pointer = %p | type = NUM | value = %c | father = %p | left = %p | right = %p}\"]\n", node, rank, node, node->value.char_value, node->father, node->left, node->right);
        }
    }

    if (node->left != NULL) {
        fprintf(file, "\tnode%p->node%p[color = \"#2f00ffd0\"; tailport=\"s\", headport=\"n\", weight = 1];\n", node, node->left);
        graphic_dump_node(node->left, rank+1, file);
    }

    if (node->right != NULL) {
        fprintf(file, "\tnode%p->node%p[color = \"#1100ffd0\"; tailport=\"s\", headport=\"n\", weight = 1];\n", node, node->right);
        graphic_dump_node(node->right, rank+1, file);
    }

}

void print_nodes_file(const node_t* node, FILE* data_file) {

    assert(node != NULL);
    assert(data_file != NULL);

    fprintf(data_file, "(");

    if (node->type == type_var) {
        fprintf(data_file, "\"%c\" ", node->value.char_value);
    }
    if (node->type == type_oper) {
        if (node->data_type == TYPE_CHAR) {
            fprintf(data_file, "\"%c\" ", node->value.char_value);
        }
        if (node->data_type == TYPE_STRING) {
            fprintf(data_file, "\"%s\" ", node->value.string_value);
        }
    }
    if (node->type == type_num) {
        if (node->data_type == TYPE_INT) {
            fprintf(data_file, "\"%d\" ", node->value.int_value);
        }
        else if (node->data_type == TYPE_DOUBLE) {
            fprintf(data_file, "\"%lg\" ", node->value.double_value);
        }
        else if (node->data_type == TYPE_CHAR) {
            fprintf(data_file, "\"%c\" ", node->value.char_value);
        }
    }

    if (node->left != NULL) {
        print_nodes_file(node->left, data_file);
    }

    if (node->right != NULL) {
        print_nodes_file(node->right, data_file);
    }

    if (node->right == NULL && node->type != type_oper) {
        fprintf(data_file, "nil ");
    }

    if (node->left == NULL && node->type != type_oper) {
        fprintf(data_file, "nil ");
    }

    //fprintf(data_file, ")");

}

FILE* write_data(const node_t* node) {
    FILE *data_file = fopen("tree_difirentiator_data.txt", "w");
    assert(data_file != NULL);

    print_nodes_file(node, data_file);
    fprintf(data_file, "$");

    fclose(data_file);
    return data_file;
}

node_t* translate_data(char** big_string, node_t** root, int* count_var) {
    assert(big_string != NULL);

    int len = 0;
    skip_spaces(big_string);
    if (**big_string == '(') {
        (*big_string)++;
        char node_name[50] = "";
        sscanf(*big_string, "\"%[^\"]\"%n", node_name, &len);
        (*big_string) += len;
        node_t* new_node = check_string_type(node_name, count_var);
        //node_t* new_node = create_node(node_name);
        skip_spaces(big_string);
        if (*root == NULL) {
            *root = new_node;
        }
        //printf("%c\n", node_name);
        //check_param_type(node_name, new_node, count_var);
        new_node->father = *root;
        new_node->left = translate_data(big_string, &new_node, count_var);
        new_node->right = translate_data(big_string, &new_node, count_var);

        (*big_string)++;
        return new_node;
    }
    else if (**big_string == 'n') {
        (*big_string) += strlen("nil");
        skip_spaces(big_string);

        return NULL;
    }
    return NULL;
}

node_t* check_string_type(const char* string, int* count_var) {
    assert(string != NULL);

    static int x_flag = 0;
    static int y_flag = 0;

    size_t string_len = strlen(string);
    node_t* new_node = NULL;
    char* end_ptr = {0};

    if (string_len == 1) {
        if (string[0] >= ASCII_0 && string[0] <= ASCII_9) {
            new_node = create_double_node((double)(string[0]-'0'));
            new_node->type = type_num;
        }
        else if (string[0] == ASCII_e) {
            new_node = create_char_node('e');
            new_node->type = type_num;
        }
        else if (string[0] == ASCII_X) {
            new_node = create_char_node(string[0]);
            new_node->type = type_var;
            if(x_flag == 0) {
                (*count_var)++;
                x_flag = 1;
            }
        }
        else if (string[0] == ASCII_Y) {
            new_node = create_char_node(string[0]);
            new_node->type = type_var;
            if(y_flag == 0) {
                (*count_var)++;
                y_flag = 1;
            }
        }
        else {
            new_node = create_char_node(string[0]);
            new_node->type = type_oper;
        }
        return new_node;
    }

    else {
        long num_value = strtol(string, &end_ptr, 10);
        if (*end_ptr == '\0') {
            new_node = create_int_node((int)num_value);
            new_node->type = type_num;
            return new_node;
        }

        double double_value = strtod(string, &end_ptr);
        if (*end_ptr == '\0') {
            new_node = create_double_node(double_value);
            new_node->type = type_num;
            return new_node;
        }

        new_node = create_string_node(string);
        new_node->type = type_oper;
        return new_node;
    }
}

void get_variable(int* var_data, int index) {
    assert(var_data != NULL);

    int x = 0;
    int y = 0;

    if (index == 0) {
        printf("What is x equal to? (enter your number)\n");
        scanf("%d", &x);
        var_data[index] = x;
    }
    else if (index == 1) {
        printf("What is y equal to? (enter your number)\n");
        scanf("%d", &y);
        var_data[index] = y;
    }
}

void get_variables(int* var_data, int count_var) {
    assert(var_data != NULL);

    for (int index = 0; index < count_var; index++) {
        get_variable(var_data, index);
    }
}

double calculate_tree_with_var(node_t* cur_node, int* var_data) {
    assert(var_data != NULL);
    assert(cur_node != NULL);

    double result = 0;
    double res_left = 0;
    double res_right = 0;

    if (cur_node->type == type_var) {
        if (cur_node->value.char_value == 'x') {
            return var_data[X_INDEX];
        }
        else if (cur_node->value.char_value == 'y') {
            return var_data[Y_INDEX];
        }
    }

    if (cur_node->type == type_num) {
        return cur_node->value.double_value;
    }

    if (cur_node->type == type_oper) {
        if (cur_node->left != NULL) {
            res_left = calculate_tree_with_var(cur_node->left, var_data);
        }
        if (cur_node->right != NULL) {
            res_right = calculate_tree_with_var(cur_node->right, var_data);
        }
        if (cur_node->data_type == TYPE_CHAR) {
            if (cur_node->value.char_value == '+') {
                result = res_left + res_right;
            }
            else if (cur_node->value.char_value == '*') {
                result = res_left * res_right;
            }
            else if (cur_node->value.char_value == '/') {
                result = res_left / res_right;
            }
            else if (cur_node->value.char_value == '-') {
                result = res_left - res_right;
            }
            else if (cur_node->value.char_value == '^') {
                result = pow(res_left, res_right);
            }
        }
        else if (cur_node->data_type == TYPE_STRING) {
            if (strcmp(cur_node->value.string_value, "sin") == 0) {
                if (cur_node->left != NULL) {
                    result = sin(res_left);
                }
                if (cur_node->right != NULL) {
                    result = sin(res_right);
                }
            }
            else if (strcmp(cur_node->value.string_value, "cos") == 0) {
                if (cur_node->left != NULL) {
                    result = cos(res_left);
                }
                if (cur_node->right != NULL) {
                    result = cos(res_right);
                }
            }
            else if (strcmp(cur_node->value.string_value, "log") == 0) {
                if (cur_node->left->value.char_value == 'e') {
                    result = log(res_right);
                }
            }
        }

    }
    return result;
}

double calculate_tree(node_t* cur_node) {
    assert(cur_node != NULL);

    double result = 0;

    if (cur_node->type == type_num) {
        if (cur_node->data_type == TYPE_INT) {
            return (double)cur_node->value.int_value;
        }
        else if (cur_node->data_type == TYPE_DOUBLE) {
            return cur_node->value.double_value;
        }
    }

    if (cur_node->type == type_oper) {
        double res_left = calculate_tree(cur_node->left);
        double res_right = calculate_tree(cur_node->right);

        if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '+') {
            result = res_left + res_right;
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '*') {
            result = res_left * res_right;
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '/') {
            result = res_left / res_right;
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '-') {
            result = res_left - res_right;
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '^') {
            result = pow(res_left, res_right);
        }
        else if (cur_node->data_type == TYPE_STRING && strcmp(cur_node->value.string_value, "log") == 0) {
            if (cur_node->left->data_type == TYPE_CHAR && cur_node->right->data_type == TYPE_CHAR && cur_node->left == cur_node->right) {
                return 1;
            }
        }
    }
    return result;
}

node_t* copy_nodes(node_t* cur_node) {
    assert(cur_node != NULL);
    node_t* new_node = NULL;

    if (cur_node->data_type == TYPE_INT) {
        new_node = create_int_node(cur_node->value.int_value);
        new_node->data_type = TYPE_INT;
    }
    if (cur_node->data_type == TYPE_CHAR) {
        new_node = create_char_node(cur_node->value.char_value);
        new_node->data_type = TYPE_CHAR;
    }
    if (cur_node->data_type == TYPE_STRING) {
        new_node = create_string_node(cur_node->value.string_value);
        new_node->data_type = TYPE_STRING;
    }
    if (cur_node->data_type == TYPE_DOUBLE) {
        new_node = create_double_node(cur_node->value.double_value);
        new_node->data_type = TYPE_DOUBLE;
    }

    new_node->type = cur_node->type;

    if (cur_node->left != NULL) {
        new_node->left = copy_nodes(cur_node->left);
        new_node->left->father = new_node;
    }

    if (cur_node->right != NULL) {
        new_node->right = copy_nodes(cur_node->right);
        new_node->right->father = new_node;
    }

    return new_node;
}

void set_node_left(node_t* father_node, node_t* left_node) {
    father_node->left = left_node;
    left_node->father = father_node;
    //printf("left father = %p\n", father_node);
}

void set_node_right(node_t* father_node, node_t* right_node) {
    father_node->right = right_node;
    right_node->father = father_node;
    //printf("right father = %p\n", father_node);
}

int check_variables_in_tree(node_t* cur_node) {
    assert(cur_node != NULL);
    int result_left = 0;
    int result_right = 0;

    if (cur_node->type == type_var) {
        return 1;
    }

    if (cur_node->left != NULL) {
        result_left = check_variables_in_tree(cur_node->left);
    }

    if (cur_node->right != NULL) {
        result_right = check_variables_in_tree(cur_node->right);
    }

    return result_left || result_right;
}

node_t* difirentiate_tree(node_t* cur_node, char dif_var, node_t** dif_root) {
    assert(cur_node != NULL);

    node_t* new_node = NULL;

    if (cur_node->type == type_num) {
        new_node = create_double_node(0);
        if (*dif_root == NULL) {
            *dif_root = new_node;
            new_node->father = *dif_root;
        }

        new_node->type = type_num;
    }
    if (cur_node->type == type_var) {
        if (cur_node->value.char_value == dif_var) {
            new_node = create_double_node(1);
        }
        else {
            new_node = create_double_node(0);
        }
        new_node->type = type_num;

        if (*dif_root == NULL) {
            *dif_root = new_node;
            new_node->father = *dif_root;
        }
    }
    if (cur_node->type == type_oper) {
        for (int i = 0; i <= oper_log; i++) {
            if (cur_node->data_type == TYPE_CHAR && i < oper_sin) {
                if (cur_node->value.char_value == data_operations[i].value.char_value) {
                    new_node = data_operations[i].func(cur_node, dif_var, dif_root);
                }
            }
            else if (cur_node->data_type == TYPE_STRING && i >= oper_sin) {
                //printf("cur_node = %p\n", cur_node);
                //printf("value.string_value = %s\n", cur_node->value.string_value);
                //printf("data_operations[i].value.string_value = %s\n", data_operations[i].value.string_value);
                //printf("i = %d\n", i);
                //printf("%d\n", oper_log);
                if (strcmp(cur_node->value.string_value, data_operations[i].value.string_value) == 0) {
                    new_node = data_operations[i].func(cur_node, dif_var, dif_root);
                }
            }
        }
    }

    return new_node;
}

int check_tree_has_subtree(node_t* cur_node) {
    assert (cur_node != NULL);

    if (cur_node->left != NULL && cur_node->right != NULL) {
        return 1;
    }

    return 0;
}

FILE* start_latex_doc() {

    FILE* latex_file = fopen("latex_file.tex", "a");
    assert(latex_file != NULL);

    fprintf(latex_file, "\\documentclass{article}\n");
    fprintf(latex_file, "\\usepackage{tikz}\n");
    fprintf(latex_file, "\\usepackage{graphicx}\n");
    fprintf(latex_file, "\\usepackage{amsmath}\n");
    fprintf(latex_file, "\\usepackage{mathtools}\n");
    fprintf(latex_file, "\\usepackage{pgfplots}\n");
    fprintf(latex_file, "\\usetikzlibrary{intersections}\n");
    fprintf(latex_file, "\\title{MATANALIZ}\n");
    fprintf(latex_file, "\\author{Nikita Rogov, hookah department}\n");
    fprintf(latex_file, "\\begin{document}\n");
    fprintf(latex_file, "\\maketitle\n");

    //fprintf(latex_file, "\\begin{figure}[h]\n");
    //fprintf(latex_file, "\\centering\n");
    //fprintf(latex_file, "\\includegraphics[width=1\\textwidth]{matanaliz.jpg}\n");
    //fprintf(latex_file, "\\label{fig:myphoto}\n");
    //fprintf(latex_file, "\\end{figure}\n");

    return latex_file;
}

void add_to_latex(node_t* cur_node, FILE* latex_file, const char* string) {
    assert(cur_node != NULL);
    assert(latex_file != NULL);
    assert(string != NULL);

    int node_number = 0;

    fprintf(latex_file, "\\section{%s}\n", string);
    fprintf(latex_file, "Result: $");
    latex_dump_node(cur_node, latex_file, &node_number);
    fprintf(latex_file, "$\\newline\n");

}

void close_latex_file(FILE* latex_file) {
    assert(latex_file != NULL);
    fprintf(latex_file, "\n");
    fprintf(latex_file, "\\end{document}\n");
    fclose(latex_file);

    system("pdflatex -interaction=nonstopmode latex_file.tex > /dev/null 2>&1");
    system("rm -f latex_file.aux latex_file.log latex_file.out > /dev/null 2>&1");
}

int priority(node_t* cur_node) {
    assert(cur_node != NULL);

    if (cur_node->data_type == TYPE_CHAR) {
        if (cur_node->value.char_value == '+' || cur_node->value.char_value == '-') {
            return 0;
        }
        if (cur_node->value.char_value == '*' || cur_node->value.char_value == '/') {
            return 1;
        }
        if (cur_node->value.char_value == '^') {
            return 2;
        }
    }
    return 0;
}

int check_priorities_nodes(node_t* cur_node) {
    assert(cur_node != NULL);

    if (cur_node->type == type_oper && cur_node->father->type == type_oper && cur_node->data_type == TYPE_CHAR && cur_node->father->data_type == TYPE_CHAR) {
        if (priority(cur_node) >= priority(cur_node->father)) {
            return 1;
        }
    }
    return 0;
}

void latex_dump_node(node_t* cur_node, FILE* file, int* node_number) {
    assert(cur_node != NULL);
    assert(file != NULL);
    assert(node_number != NULL);

    int bracket_open_flag = 0;

    if (check_tree_has_subtree(cur_node) && *node_number != 0 && check_priorities_nodes(cur_node) == 0) {
        fprintf(file, "(");
        bracket_open_flag = 1;
    }

    (*node_number)++;

    if (cur_node->type == type_oper) {
        if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '+') {
            latex_dump_node(cur_node->left, file, node_number);
            fprintf(file, "+");
            latex_dump_node(cur_node->right, file, node_number);
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '-') {
            latex_dump_node(cur_node->left, file, node_number);
            fprintf(file, "-");
            latex_dump_node(cur_node->right, file, node_number);
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '/') {
            fprintf(file, "\\frac{");
            latex_dump_node(cur_node->left, file, node_number);
            fprintf(file, "} {");
            latex_dump_node(cur_node->right, file, node_number);
            fprintf(file, "} ");
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '*') {
            latex_dump_node(cur_node->left, file, node_number);
            fprintf(file, "\\cdot ");
            latex_dump_node(cur_node->right, file, node_number);
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '^') {
            latex_dump_node(cur_node->left, file, node_number);
            fprintf(file, "^{");
            latex_dump_node(cur_node->right, file, node_number);
            fprintf(file, "} ");
        }
        else if (cur_node->data_type == TYPE_STRING && strcmp(cur_node->value.string_value, "log") == 0) {
            fprintf(file, "\\log_{");
            latex_dump_node(cur_node->left, file, node_number);
            fprintf(file, "} {");
            latex_dump_node(cur_node->right, file, node_number);
            fprintf(file, "} ");
        }
        else if (cur_node->data_type == TYPE_STRING && strcmp(cur_node->value.string_value, "sin") == 0) {
            fprintf(file, "\\sin{");
            if (cur_node->left != NULL) {
                latex_dump_node(cur_node->left, file, node_number);
            }
            else if (cur_node->right != NULL) {
                latex_dump_node(cur_node->right, file, node_number);
            }
            fprintf(file, "} ");
        }
        else if (cur_node->data_type == TYPE_STRING && strcmp(cur_node->value.string_value, "cos") == 0) {
            fprintf(file, "\\cos{");
            if (cur_node->left != NULL) {
                latex_dump_node(cur_node->left, file, node_number);
            }
            else if (cur_node->right != NULL) {
                latex_dump_node(cur_node->right, file, node_number);
            }
            fprintf(file, "} ");
        }
    }
    else if (cur_node->type == type_var || cur_node->type == type_num) {
        if (cur_node->data_type == TYPE_CHAR) {
            fprintf(file, "%c", cur_node->value.char_value);
        }
        if (cur_node->data_type == TYPE_INT) {
            fprintf(file, "%d", cur_node->value.int_value);
        }
        if (cur_node->data_type == TYPE_DOUBLE) {
            fprintf(file, "%lg", cur_node->value.double_value);
        }
    }
    if (bracket_open_flag == 1) {
        fprintf(file, ")");
    }

}

int check_node_was_left_or_right(node_t* father, node_t* cur_node) {
    assert(cur_node != NULL);
    assert(father != NULL);

    if (father->left == cur_node) {
        return LEFT;
    }
    return RIGHT;
}

node_t* num_simplification_of_tree(node_t* cur_node, int* change_flag) {
    assert(cur_node != NULL);
    assert(change_flag != NULL);

    int change_flag_start = *change_flag;

    if (cur_node->left != NULL) {
        cur_node->left = num_simplification_of_tree(cur_node->left, change_flag);
        cur_node->left->father = cur_node;
    }

    if (cur_node->right != NULL) {
        cur_node->right = num_simplification_of_tree(cur_node->right, change_flag);
        cur_node->right->father = cur_node;
    }

    if (cur_node->type == type_oper && check_variables_in_tree(cur_node) == 0) {
        //printf("%p\n", cur_node);
        //printf("%d\n", check_variables_in_tree(cur_node));
        double result = calculate_tree(cur_node);

        cur_node->type = type_num;
        cur_node->data_type = TYPE_DOUBLE;
        cur_node->value.double_value = result;
        //printf("%lg\n", result);
        //printf("%lg\n", cur_node->value.double_value);

        free_all(cur_node->left);
        free_all(cur_node->right);

        cur_node->left = NULL;
        cur_node->right = NULL;

        (*change_flag)++;
    }

    if (change_flag_start == *change_flag) {
        *change_flag = 0;
    }


    return cur_node;
}

node_t* oper_simplification_of_tree(node_t* cur_node, int* change_flag) {
    assert(cur_node != NULL);
    assert(change_flag != NULL);
    int change_flag_start = *change_flag;

    if (cur_node->left != NULL) {
        cur_node->left = oper_simplification_of_tree(cur_node->left, change_flag);
        cur_node->left->father = cur_node;
    }

    if (cur_node->right != NULL) {
        cur_node->right = oper_simplification_of_tree(cur_node->right, change_flag);
        cur_node->right->father = cur_node;
    }

    if (cur_node->type == type_oper) {
        if (cur_node->data_type == TYPE_CHAR) {
            if (cur_node->value.char_value == '+' || cur_node->value.char_value == '-') {
                if (cur_node->right->data_type == TYPE_DOUBLE && cur_node->right->value.double_value == 0) {
                    cur_node->type = cur_node->left->type;
                    cur_node->data_type = cur_node->left->data_type;
                    if (cur_node->left->data_type == TYPE_CHAR) {
                        cur_node->value.char_value = cur_node->left->value.char_value;
                    }
                    else if (cur_node->left->data_type == TYPE_INT) {
                        cur_node->value.int_value = cur_node->left->value.int_value;
                    }
                    else if (cur_node->left->data_type == TYPE_DOUBLE) {
                        cur_node->value.double_value = cur_node->left->value.double_value;
                    }
                    else if (cur_node->left->data_type == TYPE_STRING) {
                        cur_node->value.string_value = strdup(cur_node->left->value.string_value);
                    }
                    free_all(cur_node->right);
                    cur_node->right = cur_node->left->right;
                    cur_node->left = cur_node->left->left;

                    (*change_flag)++;
                }
                else if (cur_node->value.char_value == '+' && (cur_node->left->data_type == TYPE_DOUBLE && cur_node->left->value.double_value == 0)) {
                    cur_node->type = cur_node->right->type;
                    cur_node->data_type = cur_node->right->data_type;
                    if (cur_node->right->data_type == TYPE_CHAR) {
                        cur_node->value.char_value = cur_node->right->value.char_value;
                    }
                    else if (cur_node->right->data_type == TYPE_INT) {
                        cur_node->value.int_value = cur_node->right->value.int_value;
                    }
                    else if (cur_node->right->data_type == TYPE_DOUBLE) {
                        cur_node->value.double_value = cur_node->right->value.double_value;
                    }
                    else if (cur_node->right->data_type == TYPE_STRING) {
                        cur_node->value.string_value = strdup(cur_node->right->value.string_value);
                    }
                    node_t* cur_node_right = cur_node->right->right;
                    node_t* cur_node_left = cur_node->right->left;
                    free_all(cur_node->left);
                    cur_node->right = cur_node_right;
                    cur_node->left = cur_node_left;

                    (*change_flag)++;
                }
            }
            else if (cur_node->value.char_value == '*') {
                if ((cur_node->right->data_type == TYPE_DOUBLE && cur_node->right->value.double_value == 0) || (cur_node->left->data_type == TYPE_DOUBLE && (cur_node->left->value.double_value == 0))) {
                    cur_node->type = type_num;
                    cur_node->data_type = TYPE_DOUBLE;
                    cur_node->value.double_value = 0;
                    free_all(cur_node->right);
                    free_all(cur_node->left);
                    cur_node->right = NULL;
                    cur_node->left = NULL;

                    (*change_flag)++;
                }
                else if ((cur_node->right->data_type == TYPE_DOUBLE) && (cur_node->right->value.double_value == 1)) {
                    cur_node->type = cur_node->left->type;
                    cur_node->data_type = cur_node->left->data_type;
                    if (cur_node->left->data_type == TYPE_CHAR) {
                        cur_node->value.char_value = cur_node->left->value.char_value;
                    }
                    else if (cur_node->left->data_type == TYPE_INT) {
                        cur_node->value.int_value = cur_node->left->value.int_value;
                    }
                    else if (cur_node->left->data_type == TYPE_DOUBLE) {
                        cur_node->value.double_value = cur_node->left->value.double_value;
                    }
                    else if (cur_node->left->data_type == TYPE_STRING) {
                        cur_node->value.string_value = strdup(cur_node->left->value.string_value);
                    }
                    node_t* cur_node_right = cur_node->left->right;
                    node_t* cur_node_left = cur_node->left->left;
                    free_all(cur_node->right);
                    cur_node->right = cur_node_right;
                    cur_node->left = cur_node_left;

                    (*change_flag)++;
                }
                else if (cur_node->left->data_type == TYPE_DOUBLE && (cur_node->left->value.double_value == 1)) {
                    //printf("1111111111111\n");
                    cur_node->type = cur_node->right->type;
                    cur_node->data_type = cur_node->right->data_type;
                    if (cur_node->right->data_type == TYPE_CHAR) {
                        cur_node->value.char_value = cur_node->right->value.char_value;
                    }
                    else if (cur_node->right->data_type == TYPE_INT) {
                        cur_node->value.int_value = cur_node->right->value.int_value;
                    }
                    else if (cur_node->right->data_type == TYPE_DOUBLE) {
                        cur_node->value.double_value = cur_node->right->value.double_value;
                    }
                    else if (cur_node->right->data_type == TYPE_STRING) {
                        cur_node->value.string_value = strdup(cur_node->right->value.string_value);
                    }
                    node_t* cur_node_right = cur_node->right->right;
                    node_t* cur_node_left = cur_node->right->left;
                    free_all(cur_node->left);
                    cur_node->right = cur_node_right;
                    cur_node->left = cur_node_left;

                    (*change_flag)++;
                }
            }
            else if (cur_node->value.char_value == '/') {
                if ((cur_node->right->data_type == TYPE_DOUBLE) && (cur_node->right->value.double_value == 1)) {
                    cur_node->type = cur_node->left->type;
                    cur_node->data_type = cur_node->left->data_type;
                    if (cur_node->left->data_type == TYPE_CHAR) {
                        cur_node->value.char_value = cur_node->left->value.char_value;
                    }
                    else if (cur_node->left->data_type == TYPE_INT) {
                        cur_node->value.int_value = cur_node->left->value.int_value;
                    }
                    else if (cur_node->left->data_type == TYPE_DOUBLE) {
                        cur_node->value.double_value = cur_node->left->value.double_value;
                    }
                    else if (cur_node->left->data_type == TYPE_STRING) {
                        cur_node->value.string_value = strdup(cur_node->left->value.string_value);
                    }
                    node_t* cur_node_right = cur_node->left->right;
                    node_t* cur_node_left = cur_node->left->left;
                    free_all(cur_node->right);
                    cur_node->right = cur_node_right;
                    cur_node->left = cur_node_left;

                    (*change_flag)++;
                }
                else if ((cur_node->left->data_type == TYPE_DOUBLE) && (cur_node->left->value.double_value == 0)) {
                    cur_node->type = type_num;
                    cur_node->data_type = TYPE_DOUBLE;
                    cur_node->value.double_value = 0;
                    free_all(cur_node->right);
                    free_all(cur_node->left);
                    cur_node->right = NULL;
                    cur_node->left = NULL;

                    (*change_flag)++;
                }
            }
            else if (cur_node->value.char_value == '^') {
                if ((cur_node->right->data_type == TYPE_DOUBLE) && (cur_node->right->value.double_value == 1)) {
                    cur_node->type = cur_node->left->type;
                    cur_node->data_type = cur_node->left->data_type;
                    if (cur_node->left->data_type == TYPE_CHAR) {
                        cur_node->value.char_value = cur_node->left->value.char_value;
                    }
                    else if (cur_node->left->data_type == TYPE_INT) {
                        cur_node->value.int_value = cur_node->left->value.int_value;
                    }
                    else if (cur_node->left->data_type == TYPE_DOUBLE) {
                        cur_node->value.double_value = cur_node->left->value.double_value;
                    }
                    else if (cur_node->left->data_type == TYPE_STRING) {
                        cur_node->value.string_value = strdup(cur_node->left->value.string_value);
                    }
                    node_t* cur_node_right = cur_node->left->right;
                    node_t* cur_node_left = cur_node->left->left;
                    free_all(cur_node->right);
                    cur_node->right = cur_node_right;
                    cur_node->left = cur_node_left;

                    (*change_flag)++;
                }
                else if ((cur_node->right->data_type == TYPE_DOUBLE) && (cur_node->right->value.double_value == 0)) {
                    cur_node->type = type_num;
                    cur_node->data_type = TYPE_DOUBLE;
                    cur_node->value.double_value = 1;
                    free_all(cur_node->right);
                    free_all(cur_node->left);
                    cur_node->right = NULL;
                    cur_node->left = NULL;

                    (*change_flag)++;
                }
            }
        }
    }

    if (change_flag_start == *change_flag) {
        *change_flag = 0;
    }


    return cur_node;
}

node_t* tree_simplification(node_t* cur_node) {
    assert(cur_node != NULL);

    int change_flag_1 = 0;
    int change_flag_2 = 0;
    do {
        num_simplification_of_tree(cur_node, &change_flag_1);
        oper_simplification_of_tree(cur_node, &change_flag_2);
    } while(change_flag_1 != 0 || change_flag_2 != 0);

    return cur_node;
}

node_t* get_g(const char** s) {

    node_t* val = get_e(s);

    if (**s != '$') {
        printf("syntax_error\n");
        (*s)++;
    }

    return val;
}

node_t* get_v(const char** s) {
    node_t* var_node = NULL;

    if (**s == 'x' || **s == 'y') {
        var_node = create_char_node(**s);
        var_node->type = type_var;
        (*s)++;
    }

    return var_node;
}

node_t* get_w(const char** s) {
    node_t* created_node = NULL;
    int index = 0;
    char word[10] = "";
    //printf("%s\n", *s);
    while (isalpha(**s) != 0) {
        word[index] = **s;
        //printf("%c\n", word[index]);
        (*s)++;
        index++;
    }
    word[index] = '\0';
    //printf("%s\n", *s);
    if (index == 1 && (word[0] == 'x' || word[0] == 'y')) {
        created_node = create_char_node(word[0]);
        created_node->type = type_var;
    }
    else {
        for (int i = oper_sin; i <= oper_log; i++) {
            if (strcmp(word, data_operations[i].value.string_value) == 0) {
                created_node = create_string_node(word);
                created_node->type = type_oper;
                if (i == oper_log) {
                    node_t* val_1 = get_p(s);
                    set_node_left(created_node, val_1);
                    node_t* val_2 = get_p(s);
                    set_node_right(created_node, val_2);
                }
                else {
                    node_t* val = get_p(s);
                    set_node_right(created_node, val);
                }
            }
        }
    }
    return created_node;
}

node_t* get_n(const char** s) {
    double val = 0;

    while ('0' <= **s && **s <= '9') {
        val = val * 10 + ((**s) - '0');
        (*s)++;
    }
    if (val == 0) {
        printf("syntax_error\n");
    }

    node_t* val_node = create_double_node(val);
    val_node->type = type_num;

    return val_node;
}

node_t* get_e(const char** s) {
    node_t* val = get_t(s);
    node_t* node_operation = NULL;

    while (**s == '+' || **s == '-') {
        char oper = **s;
        (*s)++;
        node_t* val_2 = get_t(s);
        if (oper == '+') {
            node_operation = create_char_node('+');
            set_node_left(node_operation, val);
            set_node_right(node_operation, val_2);
            val = node_operation;
        }
        if (oper == '-') {
            node_operation = create_char_node('-');
            set_node_left(node_operation, val);
            set_node_right(node_operation, val_2);
            val = node_operation;
        }
        node_operation->type = type_oper;
    }

    return val;
}

node_t* get_t(const char** s) {
    node_t* val = get_r(s);
    node_t* node_operation = NULL;

    while (**s == '*' || **s == '/') {
        char oper = **s;
        (*s)++;
        node_t* val_2 = get_r(s);
        if (oper == '*') {
            node_operation = create_char_node('*');
            set_node_left(node_operation, val);
            set_node_right(node_operation, val_2);
            val = node_operation;
        }
        if (oper == '/') {
            node_operation = create_char_node('/');
            set_node_left(node_operation, val);
            set_node_right(node_operation, val_2);
            val = node_operation;
        }
        node_operation->type = type_oper;
    }

    return val;
}

node_t* get_p(const char** s) {
    if (**s == '(') {
        (*s)++;
        node_t* val = get_e(s);
        (*s)++;
        return val;
    }
    else if (isdigit(**s) != 0) {
        return get_n(s);
    }
    return get_w(s);
}

node_t* get_r(const char** s) {
    node_t* val = get_p(s);
    node_t* node_operation = NULL;

    while (**s == '^') {
        char oper = **s;
        (*s)++;
        node_t* val_2 = get_p(s);
        if (oper == '^') {
            node_operation = create_char_node('^');
            set_node_left(node_operation, val);
            set_node_right(node_operation, val_2);
            val = node_operation;
        }
        node_operation->type = type_oper;
    }
    return val;
}

void latex_graphic_print_tree(node_t* cur_node, FILE* file) {
    assert(cur_node != NULL);
    assert(file != NULL);

    fprintf(file, "(");

    if (cur_node->type == type_oper) {
        if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '+') {
            latex_graphic_print_tree(cur_node->left, file);
            fprintf(file, "+");
            latex_graphic_print_tree(cur_node->right, file);
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '-') {
            latex_graphic_print_tree(cur_node->left, file);
            fprintf(file, "-");
            latex_graphic_print_tree(cur_node->right, file);
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '/') {
            fprintf(file, "(");
            latex_graphic_print_tree(cur_node->left, file);
            fprintf(file, ")/(");
            latex_graphic_print_tree(cur_node->right, file);
            fprintf(file, ")");
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '*') {
            fprintf(file, "(");
            latex_graphic_print_tree(cur_node->left, file);
            fprintf(file, ")*(");
            latex_graphic_print_tree(cur_node->right, file);
            fprintf(file, ")");
        }
        else if (cur_node->data_type == TYPE_CHAR && cur_node->value.char_value == '^') {
            latex_graphic_print_tree(cur_node->left, file);
            fprintf(file, "^(");
            latex_graphic_print_tree(cur_node->right, file);
            fprintf(file, ")");
        }
        else if (cur_node->data_type == TYPE_STRING && strcmp(cur_node->value.string_value, "log") == 0) {
            fprintf(file, "log_(");
            latex_graphic_print_tree(cur_node->left, file);
            fprintf(file, ") (");
            latex_graphic_print_tree(cur_node->right, file);
            fprintf(file, ") ");
        }
        else if (cur_node->data_type == TYPE_STRING && strcmp(cur_node->value.string_value, "sin") == 0) {
            fprintf(file, "sin(");
            if (cur_node->left != NULL) {
                latex_graphic_print_tree(cur_node->left, file);
            }
            else if (cur_node->right != NULL) {
                latex_graphic_print_tree(cur_node->right, file);
            }
            fprintf(file, ") ");
        }
        else if (cur_node->data_type == TYPE_STRING && strcmp(cur_node->value.string_value, "cos") == 0) {
            fprintf(file, "cos(");
            if (cur_node->left != NULL) {
                latex_graphic_print_tree(cur_node->left, file);
            }
            else if (cur_node->right != NULL) {
                latex_graphic_print_tree(cur_node->right, file);
            }
            fprintf(file, ") ");
        }
    }
    else if (cur_node->type == type_var || cur_node->type == type_num) {
        if (cur_node->data_type == TYPE_CHAR) {
            fprintf(file, "%c", cur_node->value.char_value);
        }
        if (cur_node->data_type == TYPE_INT) {
            fprintf(file, "%d", cur_node->value.int_value);
        }
        if (cur_node->data_type == TYPE_DOUBLE) {
            fprintf(file, "%lg", cur_node->value.double_value);
        }
    }

    fprintf(file, ")");

}

void add_graphic_to_latex(node_t* cur_node, node_t* node, FILE* file, double x_from, double x_to, double y_from, double y_to) {
    assert(cur_node != NULL);
    assert(node != NULL);
    assert(file != NULL);

    fprintf(file, "\\begin{center}\n");
    fprintf(file, "\\begin{tikzpicture}\n");
    fprintf(file, "    \\begin{axis}[\n");
    fprintf(file, "        xlabel = {$x$},\n");
    fprintf(file, "        ylabel = {$y$},\n");
    fprintf(file, "        grid = major,\n");
    fprintf(file, "        axis lines = middle,\n");
    fprintf(file, "        domain = %lg:%lg,\n", x_from, x_to);
    fprintf(file, "        restrict y to domain = %lg:%lg,\n", y_from, y_to);
    fprintf(file, "        samples = 1000,\n");
    fprintf(file, "        unbounded coords=jump,\n");
    fprintf(file, "        legend pos = north west,\n");
    fprintf(file, "        trig format plots = rad,\n");
    fprintf(file, "        ]\n");

    fprintf(file, "        \\addplot [name path=func, red, thick]{");
    latex_graphic_print_tree(cur_node, file);
    fprintf(file, "};\n");

    fprintf(file, "        \\addplot [name path=mcloren, blue, thick]{");
    latex_graphic_print_tree(node, file);
    fprintf(file, "};\n");

    fprintf(file, "        \\path[name intersections={of=func and mcloren, by={A}}];\n");
    fprintf(file, "        \\node[anchor=south east] at (A) {A};\n");
    fprintf(file, "        \\fill[red] (A) circle (2.5pt);\n");


    fprintf(file, "    \\end{axis}\n");
    fprintf(file, "\\end{tikzpicture}\n");
    fprintf(file, "\\end{center}\n");
}

double calc_factorial(int n) {
    if (n < 0) {
        return 0;
    }

    double result = 1;

    if (n == 0) {
        return result;
    }

    for (int i = 1; i <= n; i++) {
        result *= i;
    }

    return result;
}

node_t* make_mcloren(node_t* cur_node) {
    assert(cur_node != NULL);
    printf("Введите степень, до которой хотите разложить функцию:\n");
    int power = 0;
    scanf("%d", &power);

    int data[2] = {0, 0};
    node_t* res_sum = NULL;
    node_t* first_sum = NULL;
    node_t* res_node = NULL;

    double f_0 = calculate_tree_with_var(cur_node, data);
    //printf("%lg\n", f_0);

    node_t* result = create_double_node(f_0);
    result->type = type_num;


    //res_sum = result;
    //first_sum = result;

    if (power == 0) {
        return result;
    }
    node_t* current_derivative = copy_nodes(cur_node);

    for (int i = 1; i <= power; i++) {

        node_t* dif_root = NULL;
        difirentiate_tree(current_derivative, 'x', &dif_root);
        free_all(current_derivative);
        dif_root = tree_simplification(dif_root);

        double deriv_at_0 = calculate_tree_with_var(dif_root, data);
        //printf("%lg\n", deriv_at_0);

        node_t* deriv_node = create_double_node(deriv_at_0);
        deriv_node->type = type_num;

        node_t* div_node = create_char_node('/');
        div_node->type = type_oper;

        double factorial = calc_factorial(i);
        node_t* fact = create_double_node(factorial);
        fact->type = type_num;

        set_node_left(div_node, deriv_node);
        set_node_right(div_node, fact);

        node_t* mul_node = create_char_node('*');
        mul_node->type = type_oper;

        node_t* var_node = create_char_node('x');
        var_node->type = type_var;

        node_t* pow_node = create_char_node('^');
        pow_node->type = type_oper;

        node_t* num_node = create_double_node(i);
        num_node->type = type_num;

        set_node_left(pow_node, var_node);
        set_node_right(pow_node, num_node);

        set_node_left(mul_node, div_node);
        set_node_right(mul_node, pow_node);

        node_t* new_sum = create_char_node('+');
        new_sum->type = type_oper;


        set_node_left(new_sum, result);
        set_node_right(new_sum, mul_node);

        //if (i == 1) {
        //    res_node = result->father;
        //}

        result = new_sum;
        //graphic_dump(result, 0, "govneco", "");
        current_derivative = dif_root;
    }

    free_all(current_derivative);

    result = tree_simplification(result);
    return result;
}

void get_settings(const char* string, double* x_from, double* x_to, double* y_from, double* y_to) {
    assert(string != NULL);
    printf("%s\n", string);

    sscanf(string, "$\nx from %lg to %lg\ny from %lg to %lg", x_from, x_to, y_from, y_to);
}

int main() {
    initialize_files();
    FILE* latex_file = start_latex_doc();

    node_t* root = NULL;
    int count_var = 0;

    char* big_string = NULL;

    big_string = scanning(big_string);

    printf("%s", big_string);

    const char* big_string_const = big_string;

    root = get_g(&big_string_const);


    double x_from = 0;
    double y_from = 0;
    double x_to = 0;
    double y_to = 0;
    get_settings(big_string_const, &x_from, &x_to, &y_from, &y_to);

    printf("%lg\n", x_from);
    printf("%lg\n", x_to);
    printf("%lg\n", y_from);
    printf("%lg\n", y_to);

    //translate_data(&big_string, &root, &count_var);

    int var_data[3] = {};

    add_to_latex(root, latex_file, "before diferentiation");
    graphic_dump(root, 0, "main", "");

    //get_variables(var_data, count_var);

    //int a = check_variables_in_tree(root);
    //printf("%d\n", a);


    char dif_var = 'x';
    node_t* dif_root = NULL;
    difirentiate_tree(root, 'x', &dif_root);
    graphic_dump(dif_root, 0, "difirentiation", "");
    add_to_latex(dif_root, latex_file, "diferentiation");

    dif_root = tree_simplification(dif_root);
    graphic_dump(dif_root, 0, "simplification", "");
    add_to_latex(dif_root, latex_file, "simplification");

    node_t* mcloren = make_mcloren(root);
    graphic_dump(mcloren, 0, "mcloren", "");
    add_to_latex(mcloren, latex_file, "mcloren");

    add_graphic_to_latex(root, mcloren, latex_file, x_from, x_to, y_from, y_to);

    close_latex_file(latex_file);

    free_all(root);
    free_all(dif_root);


    return 0;
}




















/*
            if (cur_node->value.char_value == '+') {
                new_node = create_char_node('+');

                if (*dif_root == NULL) {
                    *dif_root = new_node;
                    new_node->father = *dif_root;
                }

                new_node->type = type_oper;

                set_node_left(new_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
                set_node_right(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));

            }

            if (cur_node->value.char_value == '-') {
                new_node = create_char_node('-');

                if (*dif_root == NULL) {
                    *dif_root = new_node;
                    new_node->father = *dif_root;
                }

                new_node->type = type_oper;

                set_node_left(new_node, difirentiate_tree(cur_node->left, dif_var, dif_root));
                set_node_right(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));
            }

            if (cur_node->value.char_value == '*') {
                new_node = create_char_node('+');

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
            }

            if (cur_node->value.char_value == '/') {
                new_node = create_char_node('/');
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

                node_t* node_2 = create_int_node(2);
                node_2->type = type_num;

                set_node_left(node_pow, copy_nodes(cur_node->right));
                set_node_right(node_pow, node_2);

                set_node_left(new_node, node_minus);
                set_node_right(new_node, node_pow);

            }

            if (cur_node->value.char_value == '^') {
                int check_var_left = check_variables_in_tree(cur_node->left);
                int check_var_right = check_variables_in_tree(cur_node->right);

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
                    node_t* node_1 = create_int_node(1);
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
                    node_t* new_node = create_char_node('*');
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
            }
            */





            /*
            if (strcmp(cur_node->value.string_value, "log") == 0) {
                new_node = create_char_node('*');
                if (*dif_root == NULL) {
                    *dif_root = new_node;
                    new_node->father = *dif_root;
                }
                new_node->type = type_oper;

                node_t* new_node_right = create_char_node('/');
                new_node_right->type = type_oper;

                set_node_left(new_node, difirentiate_tree(cur_node->right, dif_var, dif_root));
                set_node_right(new_node, new_node_right);

                node_t* node_1 = create_int_node(1);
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

            }

            if (strcmp(cur_node->value.string_value, "sin") == 0) {
                new_node = create_char_node('*');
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
            }

            if (strcmp(cur_node->value.string_value, "cos") == 0) {
                new_node = create_char_node('*');
                if (*dif_root == NULL) {
                    *dif_root = new_node;
                    new_node->father = *dif_root;
                }
                new_node->type = type_oper;

                node_t* new_node_right = create_char_node('*');
                new_node_right->type = type_oper;

                node_t* new_right_node_right = create_string_node("sin");
                new_right_node_right->type = type_oper;


                node_t* node_neg_1 = create_int_node(-1);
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
            }
        */
