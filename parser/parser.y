%debug
%{
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <error.h>
#include <errno.h>

#include "helper.h"
#include "parser.tab.h"

void yyerror(char *s)
{
fprintf(stderr,"%s\n",s);
return;
}

int yywrap()
{
    return 1;
}

#define printob printf("[")
#define printcb printf("]")
#define println printf("\n")
#define printlist(l) PrintList(l); println

void PrintList(list *l) {
    if(l) {
        if(l->first) {
            printob;
            PrintList(l->first);
            PrintList(l->rest);
            printcb;
        }
        else printf("%g ",l->value);
    }
}

int nodecount = 0;
list *NewNode(void) {
    list *temp = (list*)malloc(sizeof(list));
    if(temp) {
        nodecount++;
        temp->first = NULL;
        temp->rest = NULL;
        temp->value = 0;
    }
    else error(-1,errno,"Allocation failed at %dth new node.", nodecount+1);
    return temp;
}

void FreeRecursive(list *l) {
    if(l) {
        FreeRecursive(l->first);
        FreeRecursive(l->rest);
        free(l);
        nodecount--;
    }
}

void AddAtomToList(double num, list *l) {
    if(l) {
        if(l->first) {
            AddAtomToList(num, l->first);
            AddAtomToList(num, l->rest);
        }
        else l->value += num;
    }
}

list *Add(list *one, list *two) {
    if(!(one || two)) return NULL;
    if(one && !two) return one;
    if(!one && two) return two;
    if(one->first) {
        if(two->first) {
            one->first = Add(one->first, two->first);
            one->rest = Add(one->rest, two->rest);
            return one;
        }
        else {
            AddAtomToList(two->value, one->first);
            free(two);
            return one;
        }
    }
    else {
        AddAtomToList(one->value, two);
        free(one);
        return two;
    }
}

void MultiplyAtomToList(double num, list *l) {
    if(l) {
        if(l->first) {
            MultiplyAtomToList(num, l->first);
            MultiplyAtomToList(num, l->rest);
        }
        else l->value *= num;
    }
}

list *Multiply(list *one, list *two) {
    if(!(one || two)) return NULL;
    if(one && !two) return one;
    if(!one && two) return two;
    if(one->first) {
        if(two->first) {
            one->first = Multiply(one->first, two->first);
            one->rest = Multiply(one->rest, two->rest);
            return one;
        }
        else {
            MultiplyAtomToList(two->value, one->first);
            free(two);
            return one;
        }
    }
    else {
        MultiplyAtomToList(one->value, two);
        free(one);
        return two;
    }
}

list *lst; /* for debugging. temp. */

list *CloneList(list *src)
{
    if(!src) return NULL;
    list *new = NewNode();
    new->value = src->value;
    if(src->name) new->name = strdup(src->name);
    new->first = CloneList(src->first);
    new->rest = CloneList(src->rest);
    return new;
}

Symbol *symbol_table = NULL;

void PrintAssignment(char* name, list* val)
{
    PrintList(val);
    printf(" assigned to %s .\n",name);
}

void add_symbol(char *name, list *val)
{
    Symbol *s;
    for(s = symbol_table; s; s = s->next)
    {
        if(strcmp(s->name, name) == 0)
        {
            s->value = CloneList(val);
            return;
        }
    }
    s = malloc(sizeof(Symbol));
    s->name = strdup(name);
    s->value = CloneList(val);
    s->next = symbol_table;
    symbol_table = s;
}

int executing = 1;

int Bolexpr(const char* op, int left, int right) {
	if (strcmp(op, "<") == 0) {
		return left < right;
	} else if (strcmp(op, "<=") == 0) {
		return left <= right;
	} else if (strcmp(op, ">") == 0) {
		return left > right;
	} else if (strcmp(op, ">=") == 0) {
		return left >= right;
	} else if (strcmp(op, "==") == 0) {
		return left == right;
	} else if (strcmp(op, "!=") == 0) {
		return left != right;
	}
	return 0; // Default case
}

list *lookup_symbol(char *name)
{
    Symbol *s;
    for(s = symbol_table; s; s = s->next)
    {
        if(strcmp(s->name, name) == 0)
        {
            return CloneList(s->value);
        }
    }
    yyerror("Undefined variable");
    return NewNode();
}

%}

%token IF
%token ELSE
%token RETURN
%token WHILE
%token VAR
%token NUM
%token LOAD
%token PLOT
%token BAR
%token AVGALL
%token MINALL
%token MAXALL
%token MEDIANALL
%token FILENAME
%token FREQUENCY
%token HEATMAP
%token SCATTERPLOT
%token CLUSTER
%token SLICEROW
%token SLICECOL

%%
LINES       :   LINES STATEMENT
            |
            ;

STATEMENT 	:   CONDITIONAL
		    |   LINE
			|   LOOP
			|   VIZUAL
			;

LINE        :   EXPR '\n'                       { if(executing){printlist($1); }}
            |   VAR '=' EXPR '\n'               { if(executing){add_symbol($1->name, $3); PrintAssignment($1->name, $3); }}
            |   '\n'
            ;

/* If‐else (else block may be the empty no-op “{ }”) */
CONDITIONAL	: IF '(' BOLEXPR ')' {printf("%d", $3->value); if($3->value) { executing = 1; } else { executing = 0; } } THENBLOCK		
			;

THENBLOCK	: '{' LINES '}'	ELSEBLOCK			{ if(executing) { executing = 0;} else { executing = 1; } }
			;

ELSEBLOCK	: '{' LINES '}'						{ executing = 1; }
		    ;

/* While loop */
LOOP	    : WHILE '(' BOLEXPR ')' '{' LINES '}'
	
/* Boolean expression */
BOLEXPR		:   EXPR '<' EXPR					{ PrintList($1); printf("<"); PrintList($3); $$ = NewNode();$$->value = Bolexpr("<", $1->value, $3->value); printlist($$); }
			|	EXPR '=''<' EXPR					{ PrintList($1); printf("<="); PrintList($3); $$ = NewNode();$$->value = Bolexpr("<=", $1->value, $3->value); printlist($$); }
			|	EXPR '>' EXPR					{ PrintList($1); printf(">"); PrintList($3); $$ = NewNode();$$->value = Bolexpr(">", $1->value, $3->value); printlist($$); }
			|	EXPR '>''=' EXPR					{ PrintList($1); printf(">="); PrintList($3); $$ = NewNode();$$->value = Bolexpr(">=", $1->value, $3->value); printlist($$); }
			|	EXPR '=''=' EXPR					{ PrintList($1); printf("=="); PrintList($3); $$ = NewNode();$$->value = Bolexpr("==", $1->value, $3->value); printlist($$); }
			|	EXPR '!''=' EXPR					{ PrintList($1); printf("!="); PrintList($3); $$ = NewNode();$$->value = Bolexpr("!=", $1->value, $3->value); printlist($$); }
			;

EXPR        :   EXPR    '+'     TERM            { PrintList($1); printf("+"); PrintList($3); printf("="); $$ = Add($1,$3); printlist($$); }
            |   TERM                            { $$ = $1; }
            ;
TERM        :   TERM    '*'     FACTOR          { PrintList($1); printf("*"); PrintList($3); printf("="); $$ = Multiply($1,$3); printlist($$); }
            |   FACTOR                          { $$ = $1; }
            ;
FACTOR      :   '('     EXPR    ')'             { $$ = $2; }
            |   NUM                             { $$ = yylval; }
            |   VAR                             { $$ = lookup_symbol($1->name);}
            |   '['     LIST    ']'             { $$ = $2; }
            ;
LIST        :   NUM     EXTEND                  { $$ = NewNode(); $$->first = $1; $$->rest = $2; }
            |   VAR      EXTEND                 { $$ = NewNode(); $$->first = lookup_symbol($1->name); $$->rest = $2; }  
            |   '['     LIST    ']'     EXTEND  { $$ = NewNode(); $$->first = $2; $$->rest = $4; }
            ;
EXTEND      :   LIST                            { $$ = $1; }
            |                                   { $$ = NULL; }
            ;


/* visualization */

VIZUAL      :  LOAD FILENAME 				{
													FILE *fp = fopen("output/plot.py", "w");
													fprintf(fp, "import numpy as np\n");
													fprintf(fp, "import matplotlib.pyplot as plt\n");
													fprintf(fp, "with open(\"../preprocessor/%s\", \"r\") as file: data = file.read().split()  # Read the entire file and split by spaces\n", $2->name);
													fprintf(fp, "data = [float(x) for x in data]  # Convert the string data to floats\n");
													fclose(fp);
										      }
			|   BAR AVGALL MINALL MAXALL MEDIANALL {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# Calculate statistics\n");
														fprintf(fp,"max_value = np.max(data)\n");
														fprintf(fp,"min_value = np.min(data)\n");
														fprintf(fp,"avg_value = np.mean(data)\n");
														fprintf(fp,"median_value = np.median(data)\n");
														fprintf(fp,"# Create a bar plot for the statistics\n");
														fprintf(fp,"labels = ['Max', 'Min', 'Avg', 'Median']\n");
														fprintf(fp,"values = [max_value, min_value, avg_value, median_value]\n");
														fprintf(fp,"plt.bar(labels, values, color=['red', 'green', 'blue', 'purple'])\n");
														fprintf(fp,"# Add title and labels\n");
														fprintf(fp,"plt.title('Comparison of Max, Min, Avg, and Median')\n");
														fprintf(fp,"plt.ylabel('Value')\n");
														fprintf(fp,"plt.savefig('../output/bar_all.png')\n");
														fclose(fp);
													}
			|   BAR FREQUENCY  {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# Create a histogram for the frequency\n");
														fprintf(fp,"plt.hist(data, bins=10, color='blue', alpha=0.7)\n");
														fprintf(fp,"# Add title and labels\n");
														fprintf(fp,"plt.title('Frequency Distribution')\n");
														fprintf(fp,"plt.xlabel('Value')\n");
														fprintf(fp,"plt.ylabel('Frequency')\n");
														fprintf(fp,"plt.savefig('../output/histogram.png')\n");
														fclose(fp);
													}
			|   PLOT HEATMAP  {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# --- turn flat data into a 2D array ---\n");
														fprintf(fp,"arr = np.array(data)\n");
														fprintf(fp,"n = int(np.sqrt(arr.size))    # if your matrix is n×n\n");
														fprintf(fp,"matrix = arr.reshape((n, n))\n");

														fprintf(fp,"# --- plot the heatmap ---\n");
														fprintf(fp,"plt.imshow(matrix, \n");
																   fprintf(fp,"interpolation='nearest',  # no smoothing\n");
																   fprintf(fp,"aspect='auto')           # let the axes scale freely\n");
														fprintf(fp,"plt.colorbar()                  # show the value scale\n");
														fprintf(fp,"plt.title('Heatmap of Output Matrix')\n");
														fprintf(fp,"plt.xlabel('Column index')\n");
														fprintf(fp,"plt.ylabel('Row index')\n");
														fprintf(fp,"plt.savefig('../output/heatmap.png')\n");
														fclose(fp);
			}
			|  PLOT SCATTERPLOT {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# --- prepare x and y ---\n");
														fprintf(fp,"x = np.arange(len(data))     # 0, 1, 2, … up to data length–1\n");
														fprintf(fp,"y = np.array(data)\n");
														fprintf(fp,"# --- plot ---\n");
														fprintf(fp,"plt.scatter(x, y, s=20, alpha=0.7)  # s=marker size, alpha=transparency\n");
														fprintf(fp,"plt.xlabel('Index')\n");
														fprintf(fp,"plt.ylabel('Value')\n");
														fprintf(fp,"plt.title('Scatter Plot of Loaded Data')\n");
														fprintf(fp,"plt.grid(True, linestyle='--', alpha=0.5)\n");
														fprintf(fp,"# --- show or save ---\n");
														fprintf(fp,"plt.savefig('../output/scatter.png', dpi=300, bbox_inches='tight')\n");
														fclose(fp);
			}
			|   PLOT CLUSTER {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"from sklearn.cluster import KMeans\n");
														fprintf(fp,"# --- convert and reshape to M×2 points ---\n");
														fprintf(fp,"arr = np.array(data)\n");
														fprintf(fp,"M = arr.size // 2\n");
														fprintf(fp,"matrix = arr.reshape((M, 2))\n");
														fprintf(fp,"# --- run K-Means ---\n");
														fprintf(fp,"k = 3\n");
														fprintf(fp,"kmeans = KMeans(n_clusters=k, random_state=42)\n");
														fprintf(fp,"labels = kmeans.fit_predict(matrix)\n");
														fprintf(fp,"# --- scatter plot with colors by cluster ---\n");
														fprintf(fp,"plt.scatter(matrix[:,0], matrix[:,1],\n");
																	fprintf(fp,"c=labels,\n");
																	fprintf(fp,"cmap='tab10',\n");
																	fprintf(fp,"marker='o',\n");
																	fprintf(fp,"edgecolor='k',\n");
																	fprintf(fp,"s=50)\n");
														fprintf(fp,"# plot centers\n");
														fprintf(fp,"centers = kmeans.cluster_centers_\n");
														fprintf(fp,"plt.scatter(centers[:,0], centers[:,1],\n");
																	fprintf(fp,"c='black',\n");
																	fprintf(fp,"marker='X',\n");
																	fprintf(fp,"s=100,\n");
																	fprintf(fp,"label='Centers')\n");
														fprintf(fp,"plt.xlabel('Dimension 1')\n");
														fprintf(fp,"plt.ylabel('Dimension 2')\n");
														fprintf(fp,"plt.title(f'K-Means Clustering (k={k})')\n");
														fprintf(fp,"plt.legend()\n");
														fprintf(fp,"plt.colorbar(ticks=range(k), label='Cluster')\n");
														fprintf(fp,"plt.savefig('../output/clusters.png', dpi=300, bbox_inches='tight')\n");
														fclose(fp);
				}
			|	SLICEROW '[' NUM ']' {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# --- slice row %d ---\n", (int)$3->value);
														fprintf(fp,"# --- reshape data into a matrix ---\n");
														fprintf(fp,"# Suppose you know the number of columns (say 20 columns)\n");
														fprintf(fp,"num_columns = int(np.sqrt(len(data)))  # This assumes a square matrix for simplicity\n");
														fprintf(fp,"# Now reshape it into a matrix\n");
														fprintf(fp,"matrix = np.reshape(data, (-1, num_columns))  # -1 automatically figures out rows\n");
														fprintf(fp,"row = matrix[%d]\n",(int)$3->value);
														fprintf(fp,"# --- plot the row as a line plot ---\n");
														fprintf(fp,"plt.plot(row)\n");
														fprintf(fp,"plt.title('Row %d of Loaded Data')\n",(int)$3->value);
														fprintf(fp,"plt.xlabel('Column index')\n");
														fprintf(fp,"plt.ylabel('Value')\n");
														fprintf(fp,"plt.savefig('../output/row_%d.png', dpi=300, bbox_inches='tight')\n",(int)$3->value);
														fclose(fp);
			}
			|   SLICECOL '[' NUM ']' {
														FILE *fp = fopen("output/plot.py", "a");
														fprintf(fp,"# Calculate the number of columns for a square matrix\n");
														fprintf(fp,"num_columns = int(np.sqrt(len(data)))\n");
														fprintf(fp,"# Reshape data into a matrix\n");
														fprintf(fp,"matrix = np.reshape(data, (-1, num_columns))  # -1 automatically figures out rows\n");
														fprintf(fp,"# Extract column %d\n", (int)$3->value);
														fprintf(fp,"column = matrix[:, 5] \n");
														fprintf(fp,"# Plot the column as a line plot\n");
														fprintf(fp,"plt.plot(column)\n");
														fprintf(fp,"plt.title('Column %d of Loaded Data')\n", (int)$3->value);
														fprintf(fp,"plt.xlabel('Row index')\n");
														fprintf(fp,"plt.ylabel('Value')\n");
														fprintf(fp,"plt.savefig('../output/column_%d.png', dpi=300, bbox_inches='tight')\n", (int)$3->value);
														fclose(fp);
									}
			;
			
%%

int main() {
    yyparse();
    return 0;
}
