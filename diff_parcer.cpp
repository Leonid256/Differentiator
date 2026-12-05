#include "diff.hpp"

char* s = NULL;
int p = 0;

//____________________________________________________________________________
void parcer(tree_t* tree)
{
    size_t size_file = len_of_file(DATA_FILE);

    s = (char*)calloc(size_file + 1, sizeof(char));
    FILE* file = fopen(DATA_FILE, "r");

    fread(s, sizeof(char), size_file, file);
    fclose(file);

    tree -> root = get_g(s);
}

//____________________________________________________________________________
node_t* get_g(char* str)
{
    s = str;
    p = 0;
    node_t* root = get_e();
    if (s[p] != '$')
        syntax_error(__LINE__);
    p++;

    return root;
}

//____________________________________________________________________________
node_t* get_e()
{
    node_t* node = get_t();
    while (s[p] == '+' || s[p] == '-')
    {
        char buffer[2] = {s[p], '\0'};
        operations op = choose_op(buffer);
        p++;
        node_t* node_2 = get_t();
        node = new_node(OP, op, node, node_2, NULL);
    }

    return node;
}

//____________________________________________________________________________
node_t* get_t()
{
    node_t* node = get_pow();
    while (s[p] == '*' || s[p] == '/')
    {
        char buffer[2] = {s[p], '\0'};
        operations op = choose_op(buffer);
        p++;
        node_t* node_2 = get_pow();
        node = new_node(OP, op, node, node_2, NULL);
    }

    return node;
}

//____________________________________________________________________________
node_t* get_pow()
{
    node_t* node = get_p();
    while (s[p] == '^')
    {
        p++;
        node_t* node_2 = get_p();
        node = new_node(OP, POW, node, node_2, NULL);
    }

    return node;
}

//____________________________________________________________________________
node_t* get_p()
{
    if (s[p] == '(')
    {
        p++;
        node_t* node = get_e();
        assert(s[p] == ')');
        p++;

        return node;
    }
    if (isalpha(s[p]))
    {
        char word[BUF_OP_SIZE] = {};
        read_word(word, sizeof(word));

        operations op = choose_op(word);
        if (op == NOT_OP)
        {
            int var = choose_var(word);
            return new_node(VAR, var, NULL, NULL, NULL);
        }

        assert(s[p] == '(');
        p++;
        node_t* node = get_e();
        assert(s[p] == ')');
        p++;
        return new_node(OP, op, node, NULL, NULL);
    }
    else
        return get_n();
}

//____________________________________________________________________________
node_t* get_n()
{
    int val = 0;
    while ('0' <= s[p] && s[p] <= '9')
    {
        val = val * 10 + s[p] - '0';
        p++;
    }

    return new_node(NUM, val, NULL, NULL, NULL);
}

//____________________________________________________________________________
//____________________________________________________________________________
operations choose_op(char* str)
{
    for (int i = 0; i < LEN_OPERATIONS_ARR; i++)
    {
        if (strcmp(str, OPERATIONS[i]) == 0)
            return (operations)i;
    }

    return NOT_OP;
}

//____________________________________________________________________________
int choose_var(char* str)
{
    for (int i = 0; i < VAR_CAPACITY; i++)
    {
        if (strcmp(str, VARIABLES[i]) == 0)
            return i;
    }

    return NOT_OP;
}

//____________________________________________________________________________
void read_word(char* buf, size_t buf_size)
{
    size_t len = 0;
    while (isalpha((unsigned char)s[p]) && len + 1 < buf_size)
        buf[len++] = s[p++];

    buf[len] = '\0';
}

//____________________________________________________________________________
void syntax_error(int line)
{
    printf(MY_RED "You are fucking animal,\n"
        "error in code fuck your vrother in %s, line %d\n" CRESET, __FILE__, line);
}
