#include "SHOWINFO.h"
#include "INFORMATION_TABLES.h"
#include <stdlib.h>
#include <stdio.h>

FILE* resultfile; // --- показ технічної інформації


void Show_LexemString() {
    fprintf(resultfile, "LEXEM_STRING:");
    fprintf(resultfile, "\nRow   Col   Code   Lexem\n\n");
    for (int i = 0; i < number_lexem; ++i){
        fprintf(resultfile,"%-5d %-5d %-6d",LexemString[i].row, LexemString[i].column, LexemString[i].code);
        switch(LexemString[i].code){
        case 0 ... 255:
            for (int j = 0; j < number_singlesep; ++j){
                if(InfotableSinglesep[j].code == LexemString[i].code){
                    fprintf(resultfile," %-10s\n",InfotableSinglesep[j].lexem);
                    break;
                }
            }
            break;
        case 401 ... 500:
            for (int j = 0; j < 4; ++j){
                if(InfotableKeywords[j].code == LexemString[i].code){
                    fprintf(resultfile," %-10s\n",InfotableKeywords[j].lexem);
                    break;
                }
            }
            break;
        case 501 ... 1000:
            for (int j = 0; j < number_const; ++j){
                if(InfotableConstants[j].code == LexemString[i].code){
                    fprintf(resultfile," %-10s\n",InfotableConstants[j].lexem);
                    break;
                }
            }
            break;
        default:
            for (int j = 0; j < number_idns; ++j){
                if(InfotableIdentifiers[j].code == LexemString[i].code){
                    fprintf(resultfile," %-10s\n",InfotableIdentifiers[j].lexem);
                    break;
                }
            }
            break;
        }
    }
}

void Show_LAErrorList(){
    fprintf(resultfile,"\n\nLA_ERROR_LIST:\n");
    if (ErrorLA_ListBeg == NULL)
        return;
    ERROR_LA* error_ptr = ErrorLA_ListBeg;
    while(error_ptr != NULL){
        fprintf(resultfile,error_ptr->error_message,error_ptr->uncorrect_sim,error_ptr->row,error_ptr->column);
        error_ptr = error_ptr->right_ptr;
    }
}

void Show_InfoTables(){
    fprintf(resultfile, "\n\nINFOTABLE:  --- Keywords ---");
    fprintf(resultfile, "\nCODE   LEXEM");
    for(int i = 0; i < 4; ++i){
        fprintf(resultfile,"\n%-6d %s",InfotableKeywords[i].code, InfotableKeywords[i].lexem);
    }
    fprintf(resultfile, "\n\nINFOTABLE:  --- Identifiers ---");
    fprintf(resultfile, "\nCODE   LEXEM");
    for(int i = 0; i < number_idns; ++i){
        fprintf(resultfile,"\n%-6d %s",InfotableIdentifiers[i].code, InfotableIdentifiers[i].lexem);
    }
    fprintf(resultfile, "\n\nINFOTABLE:  --- Constants ---");
    fprintf(resultfile, "\nCODE   LEXEM");
    for(int i = 0; i < number_const; ++i){
        fprintf(resultfile,"\n%-6d %s",InfotableConstants[i].code, InfotableConstants[i].lexem);
    }
    fprintf(resultfile, "\n\nINFOTABLE:  --- Singlesep ---");
    fprintf(resultfile, "\nCODE   LEXEM");
    for(int i = 0; i < number_singlesep; ++i){
        fprintf(resultfile,"\n%-6d %s",InfotableSinglesep[i].code, InfotableSinglesep[i].lexem);
    }
    fprintf(resultfile, "\n\n");
}

void Show_ParsedTree(struct Tree *tree_ptr, int tubs_number) {
    fprintf(resultfile, "\n");
    for(int j = 0; j < tubs_number; ++j) {
        fprintf(resultfile, "|   ");
    }
    if (tree_ptr->code >= 0) {
        fprintf(resultfile, "%d", tree_ptr->code);
        fprintf(resultfile, " ");
    }
    fprintf(resultfile, tree_ptr->text);
    for (int i = 0; i < tree_ptr->kilk && tree_ptr->children[i] != NULL; ++i){
        Show_ParsedTree(tree_ptr->children[i], tubs_number+1);
    }
}

void Show_SAErrorList() {
    if (ErrorSA != NULL){
        fprintf(resultfile, "\n\n");
        fprintf(resultfile, ErrorSA->error_message, ErrorSA->row, ErrorSA->column);
    }
}

void Show_INFO(){
    resultfile = fopen("RESULT.txt", "w");
    Show_LexemString();
    Show_LAErrorList();
    Show_InfoTables();
    Show_ParsedTree(ParsedTreeLink, 0);
    Show_SAErrorList();
    fclose(resultfile);
}
