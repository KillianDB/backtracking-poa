#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    char caractere;
    const char *code;
} MorseTuple;

static const MorseTuple MORSE_DICTIONARY[] = {
    {'a', ".-"},
    {'b', "-..."},
    {'c', "-.-."},
    {'d', "-.."},
    {'e', "."},
    {'f', "..-."},
    {'g', "--."},
    {'h', "...."},
    {'i', ".."},
    {'j', ".---"},
    {'k', "-.-"},
    {'l', ".-.."},
    {'m', "--"},
    {'n', "-."},
    {'o', "---"},
    {'p', ".--."},
    {'q', "--.-"},
    {'r', ".-."},
    {'s', "..."},
    {'t', "-"},
    {'u', "..-"},
    {'v', "...-"},
    {'w', ".--"},
    {'x', "-..-"},
    {'y', "-.--"},
    {'z', "--.."},
    {'0', "-----"},
    {'1', ".----"},
    {'2', "..---"},
    {'3', "...--"},
    {'4', "....-"},
    {'5', "....."},
    {'6', "-...."},
    {'7', "--..."},
    {'8', "---.."},
    {'9', "----."},
    {'.', ".-.-.-"},
    {',', "--..--"},
    {'?', "..--.."},
    {"'", ".----."},
    {'!', "-.-.--"},
    {'/', "-..-."},
    {'(', "-.--."},
    {')', "-.--.-"},
    {'&', ".-..."},
    {':', "---..."},
    {';', "-.-.-."},
    {'=', "-...-"},
    {'+', ".-.-."},
    {'-', "-....-"},
    {'_', "..--.-"},
    {'"', ".-..-."},
    {'$', "...-..-"},
    {'@', ".--.-."}};

typedef struct
{
    char **items;
    int count_items;
    int vector_capacity;
} OptionsList;

static void initialize_options_list(OptionsList *ol)
{
    ol->items = NULL;
    ol->count_items = 0;
    ol->vector_capacity = 0;
}

static void clean_options_list(OptionsList *ol)
{
    if (!ol)
        return;
    for (int i = 0; i < ol->count_items; ++i)
        free(ol->items[i]);
    free(ol->items);
    ol->items = NULL;
    ol->count_items = ol->vector_capacity = 0;
}

static char *copy_options_list_to_realloc(const char *s)
{
    size_t L = strlen(s) + 1;
    char *p = realloc(NULL, L);
    if (p)
        memcpy(p, s, L);
    return p;
}

static void realloc_options_list(OptionsList *ol, const char *s)
{
    if (ol->count_items == ol->vector_capacity)
    {
        int nc = ol->vector_capacity ? ol->vector_capacity * 2 : 4;
        char **p = realloc(ol->items, nc * sizeof(char *));
        if (!p)
            return;
        ol->items = p;
        ol->vector_capacity = nc;
    }
    ol->items[ol->count_items++] = copy_options_list_to_realloc(s);
}

static void search(const char *s, int pos, char *out, int out_len, OptionsList *res)
{
    int n = (int)strlen(s);
    if (pos == n)
    {
        out[out_len] = '\0';
        realloc_options_list(res, out);
        return;
    }
    for (int i = 0; i < (sizeof(MORSE_DICTIONARY) / sizeof(MORSE_DICTIONARY[0])); ++i)
    {
        const char *code = MORSE_DICTIONARY[i].code;
        int k = 0;
        while (code[k] != '\0' && s[pos + k] != '\0' && s[pos + k] == code[k])
            k++;
        if (code[k] == '\0')
        {
            out[out_len] = MORSE_DICTIONARY[i].caractere;
            search(s, pos + k, out, out_len + 1, res);
        }
    }
}

static OptionsList decode_token(const char *token)
{
    OptionsList res;
    initialize_options_list(&res);
    int n = (int)strlen(token);
    if (n == 0)
        return res;
    char *out = malloc((size_t)n + 1);
    if (!out)
        return res;
    search(token, 0, out, 0, &res);
    free(out);
    return res;
}

int possible_morse_decriptions(const char *morse_code, int *counter)
{
    if (morse_code == NULL || counter == NULL)
        return 0;
    *counter = 0;

    const char *p = morse_code;
    OptionsList token_lists[256];
    int token_count = 0;

    while (*p)
    {
        while (*p == ' ')
            ++p;
        if (*p == '\0')
            break;
        const char *start = p;
        while (*p && *p != ' ')
            ++p;
        int len = (int)(p - start);
        char *token = malloc((size_t)len + 1);
        if (!token)
        {
            for (int i = 0; i < token_count; ++i)
                clean_options_list(&token_lists[i]);
            return 0;
        }
        memcpy(token, start, len);
        token[len] = '\0';
        token_lists[token_count] = decode_token(token);
        free(token);
        if (token_lists[token_count].count_items == 0)
        {
            for (int i = 0; i <= token_count; ++i)
                clean_options_list(&token_lists[i]);
            *counter = 0;
            return 0;
        }
        token_count++;
        if (token_count >= 256)
            break;
    }

    if (token_count == 0)
    {
        *counter = 1;
        return 1;
    }

    OptionsList result;
    initialize_options_list(&result);
    realloc_options_list(&result, "");

    for (int t = 0; t < token_count; ++t)
    {
        OptionsList next;
        initialize_options_list(&next);
        for (int i = 0; i < result.count_items; ++i)
        {
            for (int j = 0; j < token_lists[t].count_items; ++j)
            {
                const char *prefix = result.items[i];
                const char *word = token_lists[t].items[j];
                size_t Lp = strlen(prefix);
                size_t Lw = strlen(word);
                size_t total = Lp + (Lp ? 1 : 0) + Lw + 1;
                char *comb = malloc(total);
                if (!comb)
                    continue;
                comb[0] = '\0';
                if (Lp)
                {
                    memcpy(comb, prefix, Lp);
                    comb[Lp] = ' ';
                    memcpy(comb + Lp + 1, word, Lw);
                    comb[Lp + 1 + Lw] = '\0';
                }
                else
                {
                    memcpy(comb, word, Lw);
                    comb[Lw] = '\0';
                }
                realloc_options_list(&next, comb);
                free(comb);
            }
        }
        clean_options_list(&result);
        result = next;
    }

    for (int i = 0; i < result.count_items; ++i)
    {
        printf("Decodificacao: %s\n", result.items[i]);
    }
    *counter = result.count_items;

    for (int i = 0; i < token_count; ++i)
        clean_options_list(&token_lists[i]);
    clean_options_list(&result);

    return *counter;
}

int main()
{
    int counter = 0;
    int total = possible_morse_decriptions("...- -. .------", &counter);
    printf("Numero de interpretacoes possiveis: %d\n", total);
    return 0;
}