#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<time.h>
#include<strings.h>
void coex(char **parse,int count,int exp[],int co[])
{
     for (int i = 0; i <count+1; i++) {
        co[i] = 0; // Default coefficient is 0
        exp[i] = 0; // Default exponent is 0
    }
    for(int i=0;i<count+1;i++)
    {
        if ((parse[i][0]=='+' || parse[i][0]=='-') && parse[i][1] == 'x' && parse[i][2] == '^')
        {
            if(parse[i][0]=='+')
            {
            co[i] = 1;
            sscanf(parse[i], "+x^%d", &exp[i]);
            }
            else
            {
            co[i] = -1;
            sscanf(parse[i], "-x^%d", &exp[i]);
            }        
        }
        else if(parse[i][0] == 'x' && parse[i][1] == '^')
        {
            co[i] = 1;
            sscanf(parse[i], "x^%d", &exp[i]);
        }
        else if ((strlen(parse[i]) == 1 && parse[i][0] == 'x')||((strlen(parse[i]) == 2 && parse[i][1] == 'x')&&(parse[i][0] == '-' || parse[i][0] == '+')))
        {
        if(parse[i][0] == '-')
        {
            co[i] = -1;
            exp[i] =1;    
        }
        else
        {
        co[i] = 1;
        exp[i] =1;
        }
        }
        else if(strchr(parse[i],'x')!=NULL && strchr(parse[i],'^')!=NULL)
        {
            sscanf(parse[i],"%dx^%d",&co[i],&exp[i]);
        }
        else if(strchr(parse[i],'x')==NULL)
        {
            sscanf(parse[i], "%d", &co[i]);
            exp[i] = 0;
        }
        else if (strchr(parse[i], 'x') != NULL && strchr(parse[i], '^') == NULL)
        {
            sscanf(parse[i], "%dx", &co[i]);
            exp[i] = 1;  // Implicit exponent is 1
        }
    }
}
void pdiff(char **parse, int count, int exp[], int co[]) {
    int xp[count + 1];
    int c[count + 1];
    
    // Initialize new arrays for differentiated terms
    for (int i = 0; i <= count; i++) {
        xp[i] = exp[i];
        c[i] = co[i];
        
        // Apply differentiation rules:
        if (xp[i] > 1) {
            c[i] *= xp[i];
            xp[i]--; // Decrease exponent by 1
        } else if (xp[i] == 0) {
            c[i] = 0; // Constant term derivative is 0
        } else if (xp[i] == 1) {
            xp[i] = 0; // Linear term derivative becomes constant
        }
    }

    // Sum like terms (combine terms with the same exponent)
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j <= count; j++) {
            if (xp[i] == xp[j]) {
                c[i] += c[j];
                c[j] = 0; // Zero out the combined term
            }
        }
    }

    // Printing the differentiated polynomial:
    int first = 1;
    for (int i = 0; i <= count; i++) {
        if (c[i] != 0) {
            if (!first && c[i] > 0) {
                printf("+");
            }
            first = 0; // For handling the first term's sign properly
            if (xp[i] == 0) {
                printf("%d", c[i]);
            } else if (xp[i] == 1) {
                printf("%dx", c[i]);
            } else {
                printf("%dx^%d", c[i], xp[i]);
            }
        }
    }
}
int main()
{
    printf("Enter an expression in terms of 'x'\n");
    char* eq=(char*)malloc(1);
    if(eq==NULL)
    {
        printf("DMA FAILED!");
        return 0;
    }
    char ex;
    int i=1;
    while((ex=getchar())!='\n')
    {
        eq=(char*)realloc(eq,++i);
        if(eq==NULL)
        {
            printf("DMA FAILED!");
            return 0;
        }
        eq[i-2]=ex;
    }
    eq[i-1]='\0';
    int count=0;
    for(int i=0;i<strlen(eq);i++)
    {
        if(eq[i]=='+' || eq[i]=='-')
        {
            count++;
        }
    }
    char** parsed;
    parsed = (char**)calloc(count + 1, sizeof(char*));
    if(parsed==NULL)
    {
        printf("Dma Failed!");
        return 0;
    }
    for(int j=0;j<count+1;j++)
    {
        parsed[j]=(char*)malloc(1);
        if(parsed[j]==NULL)
        {
            printf("Dma Failed!");
            return 0;
        }
    }
    int j=1,ind=0;
    for(int i=0;i<strlen(eq);i++)
    {
        if(i!=0 &&(eq[i]=='+' || eq[i]=='-'))
        {
            parsed[ind][j-1]='\0';
            ind++;
            j=1;
        }
        parsed[ind]=(char*)realloc(parsed[ind],++j);
        if(parsed[ind]==NULL)
        {
            printf("Dma Failed!");
            return 0;
        }
        parsed[ind][j-2]=eq[i];
    }
    parsed[ind][j-1] = '\0';
    int exp[count+1];
    int co[count+1];
    coex(parsed,count,exp,co);
    int c,c1;
    char trig[5];
    printf("which type of int/diff?\n");
    printf("1. polynomial\n");
    printf("2. ln\n");
    printf("3. e\n");
    printf("4. trig\n");
    printf("Another key to exit\nchoice: ");
    scanf("%d",&c);
    switch(c)
    {
        case 1:
        printf("1. differentiation\n");
        printf("2. integration\n");
        printf("Another key to exit\nchoice: ");
        scanf("%d",&c1);
        switch(c1)
        {
            case 1:
            pdiff(parsed,count,exp,co);
            break;
            //case 2:
            //pint();
            //break;
            default:
            return 0;
        }
        break;
        case 2:
        printf("1. differentiation\n");
        printf("2. integration\n");
        printf("Another key to exit\nchoice: ");
        scanf("%d",&c1);
        switch(c1)
        {
            case 1:
            printf("(");
            pdiff(parsed,count,exp,co);
            printf(")/(%s)",eq);
            break;
            //case 2:
            //lnint();
            //break;
            default:
            return 0;
        }
        break;
        case 3:
        printf("1. differentiation\n");
        printf("2. integration\n");
        printf("Another key to exit\nchoice: ");
        scanf("%d",&c1);
        switch(c1)
        {
            case 1:
            printf("(");
            pdiff(parsed,count,exp,co);
            printf(")e^(%s)",eq);
            break;
            //case 2:
            //eint();
            //break;
            default:
            return 0;
        }
        break;
        case 4:
        printf("1. differentiation\n");
        printf("2. integration\n");
        printf("Another key to exit\nchoice: ");
        scanf("%d",&c1);
        switch(c1)
        {
            case 1:
            printf("Enter the type of trig ratio: ");
            scanf(" %[^\n]",trig);
            if(strcasecmp("sin",trig)==0)
            {
                printf("(");
                pdiff(parsed,count,exp,co);
                printf(")cos(%s)",eq);
            }
            else if(strcasecmp("cos",trig)==0)
            {
                printf("-(");
                pdiff(parsed,count,exp,co);
                printf(")sin(%s)",eq);
            }
            else if(strcasecmp("tan",trig)==0)
            {
                printf("(");
                pdiff(parsed,count,exp,co);
                printf(")(sec(%s))^2",eq);
            }
            else if(strcasecmp("cosec",trig)==0)
            {
                printf("-(");
                pdiff(parsed,count,exp,co);
                printf(")cosec(%s)cot(%s)",eq,eq);
            }
            else if(strcasecmp("sec",trig)==0)
            {
                printf("(");
                pdiff(parsed,count,exp,co);
                printf(")sec(%s)tan(%s)",eq,eq);
            }
            else if(strcasecmp("cot",trig)==0)
            {
                printf("-(");
                pdiff(parsed,count,exp,co);
                printf(")(cosec(%s))^2",eq);
            }
            else
            {
                printf("invalid ratio!");
            }
            break;
            //case 2:
            //tint();
            //break;
            default:
            return 0;
        }
    }
    for(int x=0;x<count+1;x++)
    {
        free(parsed[x]);
    }
    free(parsed);
    free(eq);
}