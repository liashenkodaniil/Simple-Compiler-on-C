#include "INFORMATION_TABLES.h"
#include "LA_LOGIC.h"
#include "SA_LOGIC.h"
#include "SHOWINFO.h"
#include <stdio.h>
#include <stdlib.h>

int main()
{
    Initialize_Infotables();
    Create_LexemString();
    Create_ParsedTree();
    Show_INFO();
    return 0;
}
