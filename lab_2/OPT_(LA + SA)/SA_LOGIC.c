#include "SA_LOGIC.h"
#include "INFORMATION_TABLES.h"
#include <stdio.h>
#include <stdlib.h>

///////////////////////////////////////////////////////////////////////
// --- Допоміжні функції задля полегшеної роботи   ////////////////////
///////////////////////////////////////////////////////////////////////
struct Tree* ADD_NewNode(char* text, int code, int children_number) { // - додати новий вузол до дерева
    struct Tree* ptr = (struct Tree*)malloc(sizeof(struct Tree));
    ptr->text = text;
    ptr->code = code;
    ptr->kilk = children_number;
    ptr->children = (struct Tree**)malloc(children_number * sizeof(struct Tree*));
    for (int i = 0; i < children_number; ++i){
        ptr->children[i] = NULL;
    }
    return ptr;
}

void ADD_NewSAError(char *error_message, unsigned int row, unsigned int column){ // - додати помилку стосовно роботи СА
    ErrorSA = (ERROR_SA*)malloc(sizeof(ERROR_SA));
    ErrorSA->error_message = error_message;
    ErrorSA->row = row;
    ErrorSA->column = column;
}

LEXEM_STRING* READ_LexemMember() { // - взяття лексеми з рядка лексем
    LEXEM_STRING* ptr;
    if (LexemStringPos == number_lexem) {
        return NULL;
    }
    ptr = &LexemString[LexemStringPos];
    LexemStringPos++;
    return ptr;
}

int NotThat_SignleSep(LEXEM_STRING* lexem_ptr, char sep) { // - перевірка на присутність конкретного роздільника
    for(int i = 0; i < number_singlesep; ++i) {
        if(InfotableSinglesep[i].code == lexem_ptr->code){
            if(InfotableSinglesep[i].lexem[0] == sep) {
                return 0;
            } else {
                return 1;
            }
        }
    }
    return 1;
}

///////////////////////////////////////////////////////////////////////
// --- Створені процедури відповідно до нетерміналів граматики   //////
///////////////////////////////////////////////////////////////////////
void Empty(struct Tree** node_ptr) { // - <empty>
    *node_ptr = ADD_NewNode("<empty>",-1,1);
}

void Identifier(struct Tree** node_ptr) { // - <identifier>
    *node_ptr = ADD_NewNode("<identifier>",-1,1);
    LEXEM_STRING *lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //identifier ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (lexem_ptr->code < 1001) {
        ADD_NewSAError("--- PARSER: ERROR->not identifier|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    char *lexem;
    for(int i = 0; i < number_idns; ++i){
        if(InfotableIdentifiers[i].code == lexem_ptr->code){
            lexem = InfotableIdentifiers[i].lexem;
            break;
        }
    }
    (**node_ptr).children[0] = ADD_NewNode(lexem,lexem_ptr->code,1);
}

void FuncIdent(struct Tree** node_ptr) { // - <function-identifier>
    *node_ptr = ADD_NewNode("<function-identifier>",-1,1);
    Identifier(&((**node_ptr).children[0])); //<identifier>
}

void ProcedureIdent(struct Tree** node_ptr) { // - <procedure-identifier>
    *node_ptr = ADD_NewNode("<procedure-identifier>",-1,1);
    Identifier(&((**node_ptr).children[0])); //<identifier>
}

void Constant(struct Tree** node_ptr) { // - <constant>
    *node_ptr = ADD_NewNode("<constant>",-1,1);
    LEXEM_STRING *lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //constant ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (lexem_ptr->code < 501 || lexem_ptr->code > 1000) {
        ADD_NewSAError("--- PARSER: ERROR->constant error|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    char *lexem;
    for(int i = 0; i < number_const; ++i){
        if(InfotableConstants[i].code == lexem_ptr->code){
            lexem = InfotableConstants[i].lexem;
            break;
        }
    }
    (**node_ptr).children[0] = ADD_NewNode(lexem,lexem_ptr->code,1);
}

void FuncCharacteristic(struct Tree** node_ptr) { // - <function-characteristic>
    *node_ptr = ADD_NewNode("<function-characteristic>",-1,4);
    LEXEM_STRING *lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //\ ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (NotThat_SignleSep(lexem_ptr, '\\')) {
        ADD_NewSAError("--- PARSER: ERROR->no '\\' after constant in the mathematical expression|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[0] = ADD_NewNode("\\",lexem_ptr->code,1);
    Constant(&((**node_ptr).children[1])); //<constant>
    if (ErrorSA != NULL)
        return;
    lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //, ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (NotThat_SignleSep(lexem_ptr, ',')) {
        ADD_NewSAError("--- PARSER: ERROR->no ',' before next constant in the mathematical expression|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[2] = ADD_NewNode(",",lexem_ptr->code,1);
    Constant(&((**node_ptr).children[3])); //<constant>
}

void Func(struct Tree** node_ptr) { // - <function>
    *node_ptr = ADD_NewNode("<function>",-1,5);
    FuncIdent(&((**node_ptr).children[0])); //<function-identifier>
    if (ErrorSA != NULL)
        return;
    LEXEM_STRING *lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //= ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (NotThat_SignleSep(lexem_ptr, '=')) {
        ADD_NewSAError("--- PARSER: ERROR->no '=' separator after function-identifier|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[1] = ADD_NewNode("=",lexem_ptr->code,1);
    Constant(&((**node_ptr).children[2])); //<constant>
    if (ErrorSA != NULL)
        return;
    FuncCharacteristic(&((**node_ptr).children[3])); //<function-characteristic>
    if (ErrorSA != NULL)
        return;
    lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //; ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (NotThat_SignleSep(lexem_ptr, ';')) {
        ADD_NewSAError("--- PARSER: ERROR->no ';' separator after mathematical expression|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[4] = ADD_NewNode(";",lexem_ptr->code,1);
}

void FuncList(struct Tree** node_ptr) { // - <function-list>
    int pos = (**node_ptr).kilk - 1;
    if (LexemStringPos == number_lexem || LexemString[LexemStringPos].code < 1001) { //identifier ?
        Empty(&((**node_ptr).children[pos])); //<empty>
        return;
    }
    Func(&((**node_ptr).children[pos])); //<function>
    if (ErrorSA != NULL)
        return;
    (**node_ptr).kilk++;
    (**node_ptr).children = realloc((**node_ptr).children, (**node_ptr).kilk * sizeof(struct Tree*));
    (**node_ptr).children[pos+1] = NULL;
    FuncList(node_ptr); //<function-list>
}

void MathFuncDeclarate(struct Tree** node_ptr) { // - <math-function-declarations>
    LEXEM_STRING *lexem_ptr = READ_LexemMember();
    if (LexemStringPos == number_lexem || lexem_ptr->code != 403) { //DEFFUNC ?
        *node_ptr = ADD_NewNode("<math-function-declarations>",-1,1);
        Empty(&((**node_ptr).children[0])); //<empty>
        LexemStringPos--;
        return;
    }
    *node_ptr = ADD_NewNode("<math-function-declarations>",-1,2);
    (**node_ptr).children[0] = ADD_NewNode("DEFFUNC",403,1);
    (**node_ptr).children[1] = ADD_NewNode("<function-list>",-1,1);
    FuncList(&((**node_ptr).children[1])); //<function-list>
}

void Declarate(struct Tree** node_ptr) { // - <declarations>
    *node_ptr = ADD_NewNode("<declarations>",-1,1);
    MathFuncDeclarate(&((**node_ptr).children[0])); //<math-function-declarations>
}
// --- ЗАХИСТ ЛАБОРАТОРНОЇ РОБОТИ --- /////////////////////////////////////////////////////////////////////
void RightPart(struct Tree** node_ptr) {
    *node_ptr = ADD_NewNode("<right-part>",-1,1);
    Identifier(&((**node_ptr).children[0])); //<identifier>
    if (ErrorSA == NULL) {
        return;
    }
    free((**node_ptr).children[0]);
    (**node_ptr).children[0] = NULL;
    LexemStringPos--;
    free(ErrorSA);
    ErrorSA = NULL;
    Constant(&((**node_ptr).children[0])); //<constant>
}

void Statement(struct Tree** node_ptr) { // - <statement>
    *node_ptr = ADD_NewNode("<statement>",-1,4);
    Identifier(&((**node_ptr).children[0])); //<identifier>
    if (ErrorSA != NULL)
        return;
    LEXEM_STRING *lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //= ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (NotThat_SignleSep(lexem_ptr, '=')) {
        ADD_NewSAError("--- PARSER: ERROR->no '=' separator after state-identifier|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[1] = ADD_NewNode("=",lexem_ptr->code,1);
    RightPart(&((**node_ptr).children[2])); //<right-part>
    if (ErrorSA != NULL)
        return;
    lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //; ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (NotThat_SignleSep(lexem_ptr, ';')) {
        ADD_NewSAError("--- PARSER: ERROR->no ';' separator after procedure-identifier|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[3] = ADD_NewNode(";",lexem_ptr->code,1);
}

void StateList(struct Tree** node_ptr) { // - <statements-list>
    int pos = (**node_ptr).kilk - 1;
    if (LexemStringPos == number_lexem || LexemString[LexemStringPos].code < 1001) { //identifier ?
        Empty(&((**node_ptr).children[pos])); //<empty>
        return;
    }
    Statement(&((**node_ptr).children[pos])); //<statement>
    if (ErrorSA != NULL)
        return;
    (**node_ptr).kilk++;
    (**node_ptr).children = realloc((**node_ptr).children, (**node_ptr).kilk * sizeof(struct Tree*));
    (**node_ptr).children[pos+1] = NULL;
    StateList(node_ptr); //<statements-list>
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Block(struct Tree** node_ptr){ // - <block>
    *node_ptr = ADD_NewNode("<block>",-1,4);
    Declarate(&((**node_ptr).children[0])); //<declarations>
    if (ErrorSA != NULL)
        return;
    LEXEM_STRING *lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //BEGIN ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (lexem_ptr->code != 402) {
        ADD_NewSAError("--- PARSER: ERROR->no start-keyword 'BEGIN'|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[1] = ADD_NewNode("BEGIN",402,1);
    (**node_ptr).children[2] = ADD_NewNode("<statements-list>",-1,1);
    StateList(&((**node_ptr).children[2])); //<statements-list>
    if (ErrorSA != NULL)
        return;
    lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //END ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (lexem_ptr->code != 404) {
        ADD_NewSAError("--- PARSER: ERROR->no end-keyword 'END' in the end of program|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[3] = ADD_NewNode("END",404,1);
}

void Program(struct Tree** node_ptr) { // - <program>
    *node_ptr = ADD_NewNode("<program>",-1,5);
    LEXEM_STRING *lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //PROGRAM ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (lexem_ptr->code != 401) {
        ADD_NewSAError("--- PARSER: ERROR->first keyword must be 'PROGRAM'|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[0] = ADD_NewNode("PROGRAM",401,1);
    ProcedureIdent(&((**node_ptr).children[1])); //<procedure-identifier>
    if (ErrorSA != NULL)
        return;
    lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //; ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (NotThat_SignleSep(lexem_ptr, ';')) {
        ADD_NewSAError("--- PARSER: ERROR->no ';' separator after procedure-identifier|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[2] = ADD_NewNode(";",lexem_ptr->code,1);
    Block(&((**node_ptr).children[3])); //<block>
    if (ErrorSA != NULL)
        return;
    lexem_ptr = READ_LexemMember();
    if (lexem_ptr == NULL) { //. ?
        ADD_NewSAError("--- PARSER: ERROR->unexpected end of program|-->pos[%d,%d]\n",LexemString[number_lexem-1].row,LexemString[number_lexem-1].column);
        return;
    } else if (NotThat_SignleSep(lexem_ptr, '.')) {
        ADD_NewSAError("--- PARSER: ERROR->no '.' separator in the end of program|-->pos[%d,%d]\n",lexem_ptr->row,lexem_ptr->column);
        return;
    }
    (**node_ptr).children[4] = ADD_NewNode(".",lexem_ptr->code,1);
}

void SignalProg() { // - <signal-program>
    ParsedTreeLink = ADD_NewNode("<signal-program>",-1,1);
    Program(&(ParsedTreeLink->children[0])); //<program>
}

///////////////////////////////////////////////////////////////////////
// --- Початок роботи синтаксичного аналізу, побудова дерева розбору///
///////////////////////////////////////////////////////////////////////
void Create_ParsedTree() {
    SignalProg(); //<signal-program>
}
