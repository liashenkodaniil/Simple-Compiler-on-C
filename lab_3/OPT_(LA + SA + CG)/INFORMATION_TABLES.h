#ifndef __INFORMATION_TABLES_H__
#define __INFORMATION_TABLES_H__


// --- Категорії символів
typedef enum {
    CAT_WHITESPACE,     // - категорія пробілів
    CAT_CONST,          // - категорія констант або ж чисел
    CAT_IDN_KEYWORDS,   // - категорія ідентифікаторів та ключових слів
    CAT_SINGLE_SEP,     // - категорія односимвольних роздільників
    CAT_BCOMM_SEP,      // - категорія (*
    CAT_ERR             // - категорія невідомих або ж недопустимих символів
} SymbolCategory;

// --- Масив атрибутів символів ASCII
const unsigned int Attributes[128];

// --- Типи кодування лексем
unsigned int startcode_const;      // - поч. кодування констант
unsigned int startcode_idns;       // - поч. кодування ідентифікаторів
unsigned int startcode_sinsep;     // - поч. кодування односим. розд.

// --- Інформаційна таблиця ключових слів
typedef struct {
    char *lexem;
    unsigned int code;
} INFOTABLE_KEYWORDS;
INFOTABLE_KEYWORDS *InfotableKeywords;

// --- Інформаційна таблиця односимвольних роздільників
typedef struct {
    char *lexem;
    unsigned int code;
} INFOTABLE_SINGLESEP;
INFOTABLE_SINGLESEP *InfotableSinglesep;
unsigned int number_singlesep;
unsigned int capacity_singlesep;

// --- Інформаційна таблиця констант
typedef struct {
    char *lexem;
    unsigned int code;
} INFOTABLE_CONST;
INFOTABLE_CONST *InfotableConstants;
unsigned int number_const;
unsigned int capacity_const;

// --- Інформаційна таблиця ідентифікаторів
typedef struct {
    char *lexem;
    unsigned int code;
} INFOTABLE_IDNS;
INFOTABLE_IDNS *InfotableIdentifiers;
unsigned int number_idns;
unsigned int capacity_idns;

// --- Закодований рядок лексем
typedef struct {
    unsigned int code;
    unsigned int row;
    unsigned int column;
} LEXEM_STRING;
LEXEM_STRING *LexemString;
unsigned int LexemStringPos; // - для синтаксичного аналізатора
unsigned int number_lexem;
unsigned int capacity_lexemstring;

// --- Згенеровані інформаційні повідомлення щодо помилок ЛА
typedef struct ERROR_LAMEMBER{
    char *error_message;
    char uncorrect_sim;
    unsigned int row;
    unsigned int column;
    struct ERROR_LAMEMBER *right_ptr;
} ERROR_LA;
ERROR_LA *ErrorLA_ListBeg;
ERROR_LA *ErrorLA_ListEnd;

// --- Згенеровані інформаційні повідомлення щодо помилок СА
typedef struct ERROR_SAMEMBER {
    char *error_message;
    unsigned int row;
    unsigned int column;
} ERROR_SA;
ERROR_SA *ErrorSA;

// --- Дерево розбору СА
typedef struct Tree {
    char *text;
    int code;
    unsigned int kilk;
    struct Tree **children;
} ParsedTree;
struct Tree *ParsedTreeLink;

// --- Ініціалізація інформаційних таблиць
void Initialize_Infotables();

#endif // __INFORMATION_TABLES_H__
