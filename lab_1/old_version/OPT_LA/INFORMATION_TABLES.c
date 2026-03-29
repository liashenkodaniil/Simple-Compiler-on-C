#include "INFORMATION_TABLES.h"
#include <stdio.h>
#include <stdlib.h>

// --- Початкова місткість та кількість елементів у відповідних інф. таблицях
unsigned int number_const = 0;           // - поч. кількість констант у табл. конст.
unsigned int capacity_const = 5;         // - поч. місткість таблиці конст.
unsigned int number_idns = 0;            // - поч. кількість ідентифікаторів у табл. ідент.
unsigned int capacity_idns = 5;          // - поч. місткість таблиці ідент.
unsigned int number_singlesep = 0;       // - поч. кількість односимвольних розд. у табл. односим. розд.
unsigned int capacity_singlesep = 3;     // - поч. місткість таблиці односим. розд.
unsigned int number_muchsep = 0;         // - поч. кількість множинних роздільників у табл. множинн. розд.
unsigned int capacity_muchsep = 2;       // - поч. місткість таблиці множинних розд.
unsigned int number_lexem = 0;           // - поч. кількість знайдених лексем
unsigned int capacity_lexemstring = 3;   // - поч. місткість рядка лексем

// --- Типи кодування лексем
unsigned int startcode_const = 501;      // - поч. кодування констант
unsigned int startcode_idns = 1001;      // - поч. кодування ідентифікаторів
unsigned int startcode_sinsep = 0;       // - поч. кодування односим. розд.
unsigned int startcode_muchsep = 301;    // - поч. кодування багатосим. розд.

// --- Масив атрибутів символів ASCII
const unsigned int Attributes[128] = {
    [0 ... 127] = CAT_ERR,

    [8 ... 13] = CAT_WHITESPACE,
    [32] = CAT_WHITESPACE,

    [48 ... 57] = CAT_CONST,

    [65 ... 90] = CAT_IDN_KEYWORDS,

    [';'] = CAT_SINGLE_SEP,
    [','] = CAT_SINGLE_SEP,
    ['.'] = CAT_SINGLE_SEP,
    ['\\'] = CAT_SINGLE_SEP,
    ['='] = CAT_SINGLE_SEP,
    [')'] = CAT_SINGLE_SEP,

    [':'] = CAT_DOUBLEDOT_SEP,

    ['('] = CAT_BCOMM_SEP,
};

// --- Ініціалізація інформаційних таблиць
void Initialize_Infotables(){
    // -- встановлення вказівників списку помилок в NULL --//
    ErrorListBeg = NULL;
    ErrorListEnd = NULL;
    // -- ініціалізація таблиці ключових слів -- //
    InfotableKeywords = (INFOTABLE_KEYWORDS*)malloc(4 * sizeof(INFOTABLE_KEYWORDS));
    InfotableKeywords[0].lexem = "PROGRAM";
    InfotableKeywords[0].code = 401;
    InfotableKeywords[1].lexem = "BEGIN";
    InfotableKeywords[1].code = 402;
    InfotableKeywords[2].lexem = "DEFFUNC";
    InfotableKeywords[2].code = 403;
    InfotableKeywords[3].lexem = "END";
    InfotableKeywords[3].code = 404;
    // -- виділення пам'яті під майбутні ідентифікатори інф. табл. ідентифікаторів -- //
    InfotableIdentifiers = (INFOTABLE_IDNS*)malloc(capacity_idns * sizeof(INFOTABLE_IDNS));
    // -- виділення пам'яті під майбутні константи інф. табл. констант -- //
    InfotableConstants = (INFOTABLE_CONST*)malloc(capacity_const * sizeof(INFOTABLE_CONST));
    // -- виділення пам'яті під майбутні односимвольні роздільники інф. табл. односим. роздільників -- //
    InfotableSinglesep = (INFOTABLE_SINGLESEP*)malloc(capacity_singlesep * sizeof(INFOTABLE_SINGLESEP));
    // -- виділення пам'яті під майбутні множинні роздільнкии інф. таблиці множинн. роздільників -- //
    InfotableMuchsep = (INFOTABLE_MUCHSEP*)malloc(capacity_muchsep * sizeof(INFOTABLE_MUCHSEP));
    // -- виділення пам'яті під майбутні лексеми -- //
    LexemString = (LEXEM_STRING*)malloc(capacity_lexemstring * sizeof(LEXEM_STRING));
};
