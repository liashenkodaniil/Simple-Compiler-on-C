#ifndef __INFORMATION_TABLES_H__
#define __INFORMATION_TABLES_H__


// --- Категорії символів
typedef enum {
    CAT_WHITESPACE,     // - категорія пробілів
    CAT_CONST,          // - категорія констант або ж чисел
    CAT_IDN_KEYWORDS,   // - категорія ідентифікаторів та ключових слів
    CAT_SINGLE_SEP,     // - категорія односимвольних роздільників
    CAT_DOUBLEDOT_SEP,  // - категорія :, :=
    CAT_BCOMM_SEP,      // - категорія (, (*
    CAT_ERR             // - категорія невідомих або ж недопустимих символів
} SymbolCategory;

// --- Масив атрибутів символів ASCII
const unsigned int Attributes[128];

// --- Типи кодування лексем
unsigned int startcode_const;      // - поч. кодування констант
unsigned int startcode_idns;       // - поч. кодування ідентифікаторів
unsigned int startcode_sinsep;     // - поч. кодування односим. розд.
unsigned int startcode_muchsep;    // - поч. кодування багатосим. розд.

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

// --- Інформаційна таблиця багато-символьних роздільників
typedef struct {
    char *lexem;
    unsigned int code;
} INFOTABLE_MUCHSEP;
INFOTABLE_MUCHSEP *InfotableMuchsep;
unsigned int number_muchsep;
unsigned int capacity_muchsep;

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
unsigned int number_lexem;
unsigned int capacity_lexemstring;

// --- Згенеровані інформаційні повідомлення щодо помилок
typedef struct ERROR_MEMBER{
    char *error_message;
    char uncorrect_sim;
    unsigned int row;
    unsigned int column;
    struct ERROR_MEMBER *right_ptr;
} ERROR;
ERROR *ErrorListBeg;
ERROR *ErrorListEnd;

// --- Ініціалізація інформаційних таблиць
void Initialize_Infotables();

#endif // __INFORMATION_TABLES_H__
