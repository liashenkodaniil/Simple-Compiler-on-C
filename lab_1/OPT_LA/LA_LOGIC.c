#include "LA_LOGIC.h"
#include "INFORMATION_TABLES.h"
#include <stdio.h>

// --- Тимчасовий буфер під запис лексеми
int buffer_loc = 0;
char LexemBuffer[256];

// -- ініціалізація змінних для підрахунку № рядка та № стовпця -- //
int row = 1, column = 1;
int comm_row = 1, comm_col = 1;

// --- Додача виділеної лексеми до рядка + запис лексеми до інф. таблиці
void Out_Lexem(void **InfoTable, unsigned int *capacity, unsigned int *members_number, unsigned int *member_code, size_t struct_size){
    // -- універсальний низькорівневий вказівник на код лексеми в інормаційній таблиці
    unsigned int *codechosen_lexem = NULL;
    // -- виділення пам'яті в інф. табл. на майбутні лексеми -- //
    if(*members_number + 1 == *capacity){
        *capacity += *capacity / 2;
        *InfoTable = realloc(*InfoTable, (*capacity) * struct_size);
    }
    // -- пошук лексеми в інф. таблиці -- //
    int found_flag = 0;
    int j = 0;
    char *base = (char*)(*InfoTable);   // - перший байт масиву структур
    for(int i = 0; i < *members_number; ++i){
        void *array_member = base + (i * struct_size); // - конкретний елемент масиву
        char **char_vkaz = (char**)array_member; // - вказівник що вказує на елемент, одночасно вказує на текст
        char *lexem = *char_vkaz;   // - вказівник на конкретну лексему
        while(lexem[j] == LexemBuffer[j]){
            if(LexemBuffer[j] == '\0'){
                found_flag = 1;
                break;
            }
            ++j;
        }
        j = 0;
        if(found_flag == 1){
            codechosen_lexem = (unsigned int*)(((char*)array_member) + sizeof(char*));
            break;
        }
    }
    if(found_flag == 0){
        char *new_struct_ptr = base + ((*members_number) * struct_size);
        char **dest_lexem_ptr = (char**)new_struct_ptr;
        unsigned int *code_ptr = (unsigned int*)(new_struct_ptr += sizeof(char*));
        *dest_lexem_ptr = (char*)malloc(buffer_loc + 1);
        *code_ptr = *member_code;
        codechosen_lexem = code_ptr;
        ++(*member_code);
        for (int i = 0; i <= buffer_loc; ++i)
            (*dest_lexem_ptr)[i] = LexemBuffer[i];
        ++(*members_number);
    }
    // -- запис лексеми до рядка лексем -- //
    if(number_lexem + 1 == capacity_lexemstring){
        capacity_lexemstring += capacity_lexemstring / 2;
        LexemString = realloc(LexemString, capacity_lexemstring * sizeof(LEXEM_STRING));
    }
    LexemString[number_lexem].code = *codechosen_lexem;
    LexemString[number_lexem].column = column - buffer_loc;
    LexemString[number_lexem].row = row;
    ++number_lexem;
}

void Add_UnclosedCommError(){
    if(ErrorListBeg == NULL){
        ErrorListBeg = ErrorListEnd = (ERROR*)malloc(sizeof(ERROR));
        ErrorListEnd->right_ptr = NULL;
    } else {
        ErrorListEnd->right_ptr = (ERROR*)malloc(sizeof(ERROR));
        ErrorListEnd = ErrorListEnd->right_ptr;
        ErrorListEnd->right_ptr = NULL;
    }
    ErrorListEnd->error_message = "--- LEXER: ERROR->unclosed comm '(%c'; pos:[%d,%d]\n";
    ErrorListEnd->row = comm_row;
    ErrorListEnd->column = comm_col;
    ErrorListEnd->uncorrect_sim = '*';
}

// --- Створення рядка лексем
void Create_LexemString(){
    // -- відкриття файлу із текстом програми -- //
    FILE* programfile = fopen("TEST_PROGRAM.txt", "r");
    // -- ініціалізація інформаційних таблиць -- //
    Initialize_Infotables();
    // -- допоміжні змінні -- //
    int i = 0, j = 0;
    int found_flag = 0, keyword_flag = 0;
    int end_flag = 0;
    // -- автомат станів лексичного аналізатора -- //
    int symbol = fgetc(programfile);
    while(symbol != EOF){
    switch(Attributes[symbol]){
    case CAT_CONST:
            LexemBuffer[buffer_loc] = (char)symbol;
            LexemBuffer[buffer_loc+=1] = '\0';
            symbol = fgetc(programfile);
            ++column;
            while(Attributes[symbol] == CAT_CONST){
                LexemBuffer[buffer_loc] = (char)symbol;
                LexemBuffer[buffer_loc+=1] = '\0';
                symbol = fgetc(programfile);
                ++column;
            }
            switch(symbol){
            case '.':
                LexemBuffer[buffer_loc] = (char)symbol;
                LexemBuffer[buffer_loc+=1] = '\0';
                symbol = fgetc(programfile);
                ++column;
                if (Attributes[symbol] != CAT_CONST){
                    LexemBuffer[buffer_loc-1] = '\0';
                    Out_Lexem((void**)&InfotableConstants, &capacity_const, &number_const, &startcode_const, sizeof(INFOTABLE_CONST));
                    LexemBuffer[0] = '.';
                    LexemBuffer[1] = '\0';
                    Out_Lexem((void**)&InfotableSinglesep, &capacity_singlesep, &number_singlesep, &startcode_sinsep, sizeof(INFOTABLE_SINGLESEP));
                    break;
                }
                while(Attributes[symbol] == CAT_CONST){
                    LexemBuffer[buffer_loc] = (char)symbol;
                    LexemBuffer[buffer_loc+=1] = '\0';
                    symbol = fgetc(programfile);
                    ++column;
                }
                Out_Lexem((void**)&InfotableConstants, &capacity_const, &number_const, &startcode_const, sizeof(INFOTABLE_CONST));
                break;
            default:
                Out_Lexem((void**)&InfotableConstants, &capacity_const, &number_const, &startcode_const, sizeof(INFOTABLE_CONST));
            }
        break;
    case CAT_IDN_KEYWORDS:
        keyword_flag = 0;
        LexemBuffer[buffer_loc] = (char)symbol;
        LexemBuffer[buffer_loc+=1] = '\0';
        symbol = fgetc(programfile);
        ++column;
        while(Attributes[symbol] == CAT_IDN_KEYWORDS || Attributes[symbol] == CAT_CONST){
            LexemBuffer[buffer_loc] = (char)symbol;
            LexemBuffer[buffer_loc+=1] = '\0';
            if (Attributes[symbol] == CAT_CONST && keyword_flag == 0)
                keyword_flag = 1;
            symbol = fgetc(programfile);
            ++column;
        }
        if (keyword_flag == 1) {
            Out_Lexem((void**)&InfotableIdentifiers, &capacity_idns, &number_idns, &startcode_idns, sizeof(INFOTABLE_IDNS));
            break;
        }
        // -- пошук теоретичного ключового слова -- //
        i = 0, j = 0;
        found_flag = 0;
        for (i = 0; i < 4; ++i){
            while(InfotableKeywords[i].lexem[j] == LexemBuffer[j]){
                if(LexemBuffer[j] == '\0'){
                    found_flag = 1;
                    break;
                }
                ++j;
            }
            if (found_flag == 1){
                break;
            }
            j = 0;
        }
        switch(found_flag){
        case 0:
            Out_Lexem((void**)&InfotableIdentifiers, &capacity_idns, &number_idns, &startcode_idns, sizeof(INFOTABLE_IDNS));
            break;
        case 1:
            // -- запис лексеми до рядка лексем -- //
            if(number_lexem + 1 == capacity_lexemstring){
                capacity_lexemstring += capacity_lexemstring / 2;
                LexemString = realloc(LexemString, capacity_lexemstring * sizeof(LEXEM_STRING));
            }
            LexemString[number_lexem].code = InfotableKeywords[i].code;
            LexemString[number_lexem].column = column - buffer_loc;
            LexemString[number_lexem].row = row;
            ++number_lexem;
            break;
        }
        break;
    case CAT_SINGLE_SEP:
        LexemBuffer[buffer_loc] = (char)symbol;
        LexemBuffer[buffer_loc+=1] = '\0';
        symbol = fgetc(programfile);
        ++column;
        startcode_sinsep = (int)LexemBuffer[0];
        Out_Lexem((void**)&InfotableSinglesep, &capacity_singlesep, &number_singlesep, &startcode_sinsep, sizeof(INFOTABLE_SINGLESEP));
        break;
    case CAT_BCOMM_SEP:
        comm_col = column;
        comm_row = row;
        symbol = fgetc(programfile);
        ++column;
        switch(symbol){
        case '*':
            symbol = fgetc(programfile);
            ++column;
            while(symbol != EOF){
                while(symbol != '*'){
                    switch(Attributes[symbol]){
                    case CAT_WHITESPACE:
                        switch(symbol){
                        case 32:// - пробіл
                            ++column;
                            break;
                        case 8:// - backspace
                            if (column > 1) --column;
                            break;
                        case 9:// - горизонтальна табуляція
                            column += 4 - ((column - 1) % 4);
                            break;
                        case 12:// - перехід на нову сторінку
                        case 11:// - вертикальна табуляція
                        case 10:// - перехід на новий рядок \n
                            ++row;
                            column = 1;
                            break;
                        }
                        symbol = fgetc(programfile);
                        break;
                    default:
                        symbol = fgetc(programfile);
                        ++column;
                        break;
                    }
                    if(symbol == EOF){
                        Add_UnclosedCommError();
                        fclose(programfile);
                        return;
                    }
                }
                symbol = fgetc(programfile);
                ++column;
                while(symbol == '*'){
                    symbol = fgetc(programfile);
                    ++column;
                }
                if(symbol == ')') {
                    symbol = fgetc(programfile);
                    ++column;
                    end_flag = 1;
                    break;
                }
            }
            if(end_flag == 1){
                end_flag = 0;
                break;
            }
            Add_UnclosedCommError();
            break;
        default:
            if(ErrorListBeg == NULL){
                ErrorListBeg = ErrorListEnd = (ERROR*)malloc(sizeof(ERROR));
                ErrorListEnd->right_ptr = NULL;
            } else {
                ErrorListEnd->right_ptr = (ERROR*)malloc(sizeof(ERROR));
                ErrorListEnd = ErrorListEnd->right_ptr;
                ErrorListEnd->right_ptr = NULL;
            }
            ErrorListEnd->error_message = "--- LEXER: ERROR->illegal symbol '%c'; pos:[%d,%d]\n";
            ErrorListEnd->row = row;
            ErrorListEnd->column = column - 1;
            ErrorListEnd->uncorrect_sim = '(';
        }
        break;
    case CAT_WHITESPACE:
        switch(symbol){
        case 32:// - пробіл
            ++column;
            break;
        case 8:// - backspace
            if (column > 1) --column;
            break;
        case 9:// - горизонтальна табуляція
            column += 4 - ((column - 1) % 4);
            break;
        case 12:// - перехід на нову сторінку
        case 11:// - вертикальна табуляція
        case 10:// - перехід на новий рядок \n
            ++row;
            column = 1;
            break;
        }
        symbol = fgetc(programfile);
        break;
    case CAT_ERR:
        if(ErrorListBeg == NULL){
            ErrorListBeg = ErrorListEnd = (ERROR*)malloc(sizeof(ERROR));
            ErrorListEnd->right_ptr = NULL;
        } else {
            ErrorListEnd->right_ptr = (ERROR*)malloc(sizeof(ERROR));
            ErrorListEnd = ErrorListEnd->right_ptr;
            ErrorListEnd->right_ptr = NULL;
        }
        ErrorListEnd->error_message = "--- LEXER: ERROR->illegal symbol '%c'; pos:[%d,%d]\n";
        ErrorListEnd->row = row;
        ErrorListEnd->column = column;
        ErrorListEnd->uncorrect_sim = (char)symbol;
        symbol = fgetc(programfile);
        ++column;
        break;
    }
    buffer_loc = 0;
  }
  fclose(programfile);
}
