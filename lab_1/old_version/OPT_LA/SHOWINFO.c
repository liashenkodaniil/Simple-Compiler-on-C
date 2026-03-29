#include "SHOWINFO.h"
#include "INFORMATION_TABLES.h"
#include <stdlib.h>
#include <stdio.h>

void Show_ErrorList(FILE* resultfile){
    fprintf(resultfile,"\n\nERROR_LIST:\n");
    if (ErrorListBeg == NULL)
        return;
    ERROR* error_ptr = ErrorListBeg;
    while(error_ptr != NULL){
        fprintf(resultfile,error_ptr->error_message,error_ptr->uncorrect_sim,error_ptr->row,error_ptr->column);
        error_ptr = error_ptr->right_ptr;
    }
}

void Show_InfoTables(FILE* resultfile){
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
    fprintf(resultfile, "\n\nINFOTABLE:  --- Muchsep ---");
    fprintf(resultfile, "\nCODE   LEXEM");
    for(int i = 0; i < number_muchsep; ++i){
        fprintf(resultfile,"\n%-6d %s",InfotableMuchsep[i].code, InfotableMuchsep[i].lexem);
    }

}

void Show_LexemString(){
    FILE* resultfile = fopen("LA_RESULT.txt", "w");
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
        case 301 ... 400:
            for (int j = 0; j < number_muchsep; ++j){
                if(InfotableMuchsep[j].code == LexemString[i].code){
                    fprintf(resultfile," %-10s\n",InfotableMuchsep[j].lexem);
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
    Show_ErrorList(resultfile);
    Show_InfoTables(resultfile);
    fclose(resultfile);
}
