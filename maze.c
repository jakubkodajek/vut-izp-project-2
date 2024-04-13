#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

//Makra na border
#define LEFT_BORDER 0
#define RIGHT_BORDER 1
#define TOP_BOTTOM_BORDER 2

//Makra na pravidlo prave a leve ruky
#define LEFT_RULE 0
#define RIGHT_RULE 1


//Struktura bludiste
typedef struct {
  int rows;
  int cols;
  unsigned char *cells;
} Map;


//Napoveda na pouzivani programu
void help(){
    printf("Program Name: Maze\n");
    printf("Created by: Jakub Kodajek\n\n");
    
    printf("Description:\n");
    printf("  Program for finding a path in a maze specified in a text file.\n\n");

    printf("Usage:\n");
    printf("  ./maze --help\n");
    printf("  ./maze --test <file.txt>\n");
    printf("  ./maze --rpath <R> <C> <file.txt>\n");
    printf("  ./maze --lpath <R> <C> <file.txt>\n");
    printf("  ./maze --shortest <R> <C> <file.txt>\n\n");

    printf("Program Arguments:\n");
    printf("  --help            Display program usage help and exit.\n");
    printf("  --test <file>     Check if the file contains a valid maze definition.\n");
    printf("  --rpath <R> <C>   Find a path through the maze from the entrance at row R and column C using the right-hand rule.\n");
    printf("  --lpath <R> <C>   Find a path through the maze from the entrance at row R and column C using the left-hand rule.\n");
    printf("  <R> must be numbers from 1 to the number of rows in the file, and <C> must be numbers from 1 to the number of columns in the file!\n");
    printf("  Both maze dimensions must be greater than 0, and values in the maze must be integers from 0 to 7 inclusive!\n");

    printf("Examples:\n");
    printf("  1. ./maze --test maze.txt\n");
    printf("  2. ./maze --rpath 6 1 maze.txt\n");
    printf("  3. ./maze --lpath 6 7 maze.txt\n");
    printf("  4. ./maze --shortest 3 7 maze.txt\n");
}

//Funkce k zjistovani hranice bunky
bool isborder(Map *map, int r, int c, int border){
    // Fiktivni stena pokud jsme mimo rozsah mapy
    if (r < 0 || r >= map->rows || c < 0 || c >= map->cols) {
        return true;
    }

    //Zjistujeme, jestli je existuje hranice
    switch (border) {
        case LEFT_BORDER: // LEFT_BORDER 
            // Pokud je 8. bit v hodnote cells 1, tak leva hranice
            return (map->cells[r * map->cols + c] & 0b00000001) != 0;
        case RIGHT_BORDER: // RIGHT_BORDER
            // Pokud je 7. bit v hodnote cells 1, tak prava hranice
            return (map->cells[r * map->cols + c] & 0b00000010) != 0;
        case 2: // TOP_BOTTOM_BORDER
            // Pokud je 7. bit v hodnote cells 1, tak spodni nebo vrchni hranice
            return (map->cells[r * map->cols + c] & 0b00000100) != 0;
        default:
            return false; // Neznamy typ hranice
    }
}

// Funkce na zjistovani, ktera hranice ma po vstupu do funkce nasledovat
// U kazde funkce isborder musime z hodnot r a c odecist 1, kvuli indexaci
int start_border(Map *map, int r, int c, int leftright){
    if (r < 0 || r > map->rows || c < 0 || c > map->cols) {
        // Pokud jsme mimo rozsah mapy, vratíme -1 (neplatná hranice)
        return -1;
    }

    /* Parita jednotlivych trojuhelniku v bludisti, 0 - \/, 1 - /\ */
    int parity = (r+c)%2;

    // Promenna, ktera nam rika, kterou hranici jsme prekrocili pri vstupu do bludiste z pohledu aktualni bunky
    // -1-zadna hranice, 0-leva hranice, 1-prava hranice a 2-spodni nebo horni hranice
    int crossed_start = 0;

    // Zjistujeme, ze ktere strany hranice jsme do do bludiste prisli
    // Levy horni roh
    //Pokud jsme v levem hornim rohu a vlevo je hranic a nahore je hranice, tak neexistuje zadny vstup
    if (r == 1 && c == 1 && isborder(map, r-1, c-1, LEFT_BORDER) && isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = -1;
    // Pokud jsme v levem hornim rohu a vlevo je hranice, tak jsme do bludiste prisli shora
    } else if (r == 1 && c == 1 && isborder(map, r-1, c-1, LEFT_BORDER)){
        crossed_start = 2;
    //  Pokud jsme v levem hornim rohu a nahore je hranice, tak jsme do bludiste prisli zleva
    } else if (r == 1 && c == 1 && isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = 0;

    // Pravy horni roh
    //Pokud jsme v pravem hornim rohu a vpravo je hranic a nahore je hranice, tak neexistuje zadny vstup
    } else if (r == 1 && c == map->cols && isborder(map, r-1, c-1, RIGHT_BORDER) && isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = -1;
    // Pokud jsme v pravem hornim rohu a vpravo je hranice, tak jsme do bludiste prisli shora
    } else if (r == 1 && c == map->cols && isborder(map, r-1, c-1, RIGHT_BORDER)){
        crossed_start = 2;
    // Pokud jsme v pravem hornim rohu a nahore je hranice, tak jsme do bludiste prisli zprava
    } else if (r == 1 && c == map->cols && isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = 1;

    // Levy spodni roh
    //Pokud jsme v levem spodnim rohu a vlevo je hranic a dole je hranice, tak neexistuje zadny vstup
    } else if (r == map->rows && c == 1 && isborder(map, r-1, c-1, LEFT_BORDER) && isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = -1;
    // Pokud jsme v levem spodnim rohu a vlevo je hranice, tak jsme do bludiste prisli zdola
    } else if (r == map->rows && c == 1 && isborder(map, r-1, c-1, LEFT_BORDER)){
        crossed_start = 2;
    // Pokud jsme v levem spodnim rohu a dole je hranice, tak jsme do bludiste prisli zleva
    } else if (r == map->rows && c == 1 && isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = 0;

    // Pravy spodni roh
    //Pokud jsme v pravem spodnim rohu a vpravo je hranice a dole je hranice, tak neexistuje zadny vstup
    } else if (r == map->rows && c == map->cols && isborder(map, r-1, c-1, RIGHT_BORDER) && isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = -1;
    // Pokud jsme v pravem spodnim rohu a vpravo je hranice, tak jsme do bludiste prisli zdola
    } else if (r == map->rows && c == map->cols && isborder(map, r-1, c-1, RIGHT_BORDER)){
        crossed_start = 2;
    // Pokud jsme v pravem spodnim rohu a dole je hranice, tak jsme do bludiste prisli zprava
    } else if (r == map->rows && c == map->cols && isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = 1;

    // Pokud jsme v prvnim radku, tak jsme prisli shora
    } else if (r == 1 && !isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = 2;
    // Pokud jsme v prvnim sloupci, tak jsme prisli zleva
    } else if (c == 1 && !isborder(map, r-1, c-1, LEFT_BORDER)){
        crossed_start = 0;
    // Pokud jsme v poslednim radku, tak jsme prisli zdola
    } else if (r == map->rows && !isborder(map, r-1, c-1, TOP_BOTTOM_BORDER)){
        crossed_start = 2;
    // Pokud jsme v poslednim sloupci, tak jsme prisli zprava
    } else if (c == map->cols && !isborder(map, r-1, c-1, RIGHT_BORDER)){
        crossed_start = 1;
    // Jinak jsme do bludiste nemohli vejit
    } else {
        crossed_start = -1;
    }

    // Neplatne R a C pro vstup do bludiste
    if (crossed_start == -1){
        printf("Invalid R and C, you cannot enter the maze!\n");
    }

    // Zjistujeme, ktere hranice se pri vstupu do bludiste mame drzet
    // Podle pravidla prave ruky
    if (leftright == RIGHT_RULE){
        // 1. prava hranice pri vstupu zleva do bludiste na lichem radku
        if (r % 2 == 1 && crossed_start == 0){
            return RIGHT_BORDER;
        // 2. dolni hranice pri vstupu zleva do bludiste na sudem radku
        } else if (r % 2 == 0 && crossed_start == 0){
            return TOP_BOTTOM_BORDER;
        // 5. horni hranice pri vstupu zprava do bludiste, pokud ma policko horni hranici
        } else if (crossed_start == 1 && parity == 0){
            return TOP_BOTTOM_BORDER;
        // 6. leva hranice pri vstupu zprava do bludiste, pokud ma policko dolni hranici
        } else if (crossed_start == 1 && parity == 1){
            return LEFT_BORDER;
        // 3. leva hranice pri vstupu shora do bludiste
        } else if (crossed_start == 2 && parity == 0){
            return LEFT_BORDER;
        // 4. prava hranice pri vstupu zdola do bludiste
        } else if (crossed_start == 2 && parity == 1){
            return RIGHT_BORDER;
        }

     // Podle pravidla leve ruky
    } else if (leftright == LEFT_RULE){
        // 1. horni hranice pri vstupu zleva do bludiste na lichem radku
        if (r % 2 == 1 && crossed_start == 0){
            return TOP_BOTTOM_BORDER;
        // 2. prava hranice pri vstupu zleva do bludiste na sudem radku
        } else if (r % 2 == 0 && crossed_start == 0){
            return RIGHT_BORDER;
        // 5. leva hranice pri vstupu zprava do bludiste, pokud ma policko horni hranic
        } else if (crossed_start == 1 && parity == 0){
            return LEFT_BORDER;
        // 6. dolni hranice pri vstupu zprava do bludiste, pokud ma policko dolni hranici
        } else if (crossed_start == 1 && parity == 1){
            return TOP_BOTTOM_BORDER;
        // 3. prava hranice pri vstupu shora do bludiste
        } else if (crossed_start == 2 && parity == 0){
            return RIGHT_BORDER;
        // 4. leva hranice pri vstupu zdola do bludiste
        } else if (crossed_start == 2 && parity == 1){
            return LEFT_BORDER;
        }
    }
    return -1;
};

// Funkce pro otevreni souboru a vraceni ukazatele na FILE
FILE* openFile(char *filename, const char *mode) {
    FILE *pF = fopen(filename, mode);

    // Kontrola, zda bylo otevreni souboru uspesne
    if (pF == NULL) {
        fprintf(stderr,"Unable to open file!\n");
    }

    return pF;
}

// Funkce pro uzavreni souboru
void closeFile(FILE *pF) {

    // Kontrola, zda bylo uzavreni uspesne
    if (fclose(pF) != 0) {
        fprintf(stderr,"Error closing file\n");
    }
}

// Konstruktor pro inicializaci struktury bludiste
void map_constructor(Map *maze, unsigned int rows, unsigned int cols) {
    // Dynamicka alokace pameti 
    maze->cells = (unsigned char *)malloc(rows * cols * sizeof(unsigned char));

    // Kontrola, zda byla alokace uspesna
    if (maze->cells == NULL) {
        fprintf(stderr, "Memory allocation error!\n");
    }

    // Inicializace atributu struktury Map
    maze->rows = rows;
    maze->cols = cols;
}

// Funkce pro uvolneni pameti a destrukci struktury bludiste
void map_destructor(Map *map) {
    // Kontrola, zda pole bunek bylo alokovano
    if (map->cells != NULL) {
        // Uvolneni pameti alokovane pro pole bunek
        free(map->cells);
        map->cells = NULL;

        // Resetovani poctu radku a sloupcu na nulu pouze pokud byla pamet alokovana
        map->rows = 0;
        map->cols = 0;
    }
}

// Funkce pro nacteni bludiste ze souboru
int loadmaze(char *filename, Map *map, int r, int c){
    FILE *pF = openFile(filename, "r");

    // Nacteme rozmery bludiste, error kdyz nacteni rozmeru je neuspesne
    if (fscanf(pF, "%d %d", &map->rows, &map->cols) != 2) {
        fprintf(stderr, "Error reading maze dimensions from file!\n");
        //Zavreni souboru
        closeFile(pF);
        return 0;
    }

    // Kontrola platnych rozmeru bludiste
    if (map->rows <= 0 || map->cols <= 0) {
        printf("Invalid maze dimensions!\n");
        closeFile(pF);
        return 0;
    }
    
    // Kontrola platnych vstupnich hodnot 
    if (r < 1 || c < 1 || r > map->rows || c > map->cols){
        printf("Invalid R and C, you're out of range of the maze!\n");
        closeFile(pF);
        return 0;
    }

    // Inicializujeme mapu
    map_constructor(map, map->rows, map->cols);

    // Nacteme jednotlive hodnoty policek bludiste
    for (int counter_rows = 0; counter_rows < map->rows; counter_rows++) {
        for (int counter_cols = 0; counter_cols < map->cols; counter_cols++) {
            // Pokud nacteni hodnot bude neuspesne, tak error, uvolneni pameti a uzavreni souboru
            if (fscanf(pF, "%hhu", &map->cells[counter_rows * map->cols + counter_cols]) != 1) {
                fprintf(stderr, "Error reading maze cell value!\n");
                map_destructor(map);
                closeFile(pF);
                return 0;
            }
        }
    }

    //Uzavreni souboru pF
    closeFile(pF);

    //Pokd bylo nacteni bludiste uspesne, return 1
    return 1;
}

//Test validity bludiste
int test(char *filename) {
    FILE *pF = openFile(filename, "r");

    //Inicializace bludiste k oktestovani
    Map test_maze;

    //Nacteni rozmeru bludiste
    if (fscanf(pF, "%d %d", &test_maze.rows, &test_maze.cols) != 2) {
        printf("Invalid\n");
        //Uzavreni souboru pF
        closeFile(pF);
        return 0;
    }

    //Neplatne rozmery
    if (test_maze.rows <= 0 || test_maze.cols <= 0) {
        printf("Invalid\n");
        //Uzavreni souboru pF
        closeFile(pF);
        return 0;
    } 

    // Alokace pameti
    map_constructor(&test_maze,test_maze.rows,test_maze.cols);

    // Promenna pro pocet hodnot v souboru
    int cell_counter = 0;

    // Promena pro testovani nactenych hodnot
    int cell_value = 0;

    // Promenne pro pohyb v souboru pro nacitani hodnot
    int test_rows = 0;
    int test_cols = 0;

    // Nacitani hodnot ze souboru do promenne cell_value, jestli bude hodnota neplatna tak bug_counter++
    while(fscanf(pF, "%d",&cell_value) == 1){
        if (cell_value < 0 || cell_value > 7){
            printf("Invalid\n");
            //Destruktor
            map_destructor(&test_maze);
            //Uzavreni souboru pF
            closeFile(pF);
            return 0;
        }

        //Ukladani hodnot do struktury maze
        if (cell_counter==0){
            test_maze.cells[test_rows * test_maze.cols + test_cols] = cell_value;
        } else if ((cell_counter % test_maze.cols) == 0){
            test_rows+=1;
            test_cols = 0;
            test_maze.cells[test_rows * test_maze.cols + test_cols] = cell_value;
        } else {
            test_cols +=1;
            test_maze.cells[test_rows * test_maze.cols + test_cols] = cell_value;
        }

        // Pocitano hodnot v souboru
        cell_counter++;
    }

    // Test, jestli jsou hranice vedle sebe stejne
    for (test_rows = 0; test_rows < test_maze.rows; test_rows ++){
        for (test_cols = 0; test_cols < test_maze.cols; test_cols ++){
            // Prava hranice a leva hranice
            if (test_cols != test_maze.cols-1){
                if(isborder(&test_maze, test_rows, test_cols, RIGHT_BORDER) != isborder(&test_maze, test_rows, test_cols+1, LEFT_BORDER)){
                    printf("Invalid\n");
                    //Destruktor
                    map_destructor(&test_maze);
                    //Uzavreni souboru pF
                    closeFile(pF);
                    return 0;
                }
            }
            // Spodni a vrchni hranice
            if (test_rows != test_maze.rows-1){
                if ((test_rows+test_cols)%2==1){
                    if(isborder(&test_maze, test_rows, test_cols, TOP_BOTTOM_BORDER) != isborder(&test_maze, test_rows+1, test_cols, TOP_BOTTOM_BORDER)){
                        printf("Invalid\n");
                        //Destruktor
                        map_destructor(&test_maze);
                        //Uzavreni souboru pF
                        closeFile(pF);
                        return 0;
                    }
                }
            }
        }
    }
    

    // Overeni, jestli pocet hodnot v souboru odpovida zadanym hodnotam v prvnim radku souboru
    if (cell_counter > (test_maze.rows*test_maze.cols) || cell_counter < (test_maze.rows*test_maze.cols)){
        printf("Invalid\n");
        //Destruktor
        map_destructor(&test_maze);
        //Uzavreni souboru pF
        closeFile(pF);
        return 0;
    }

    // Jestli proslo, tak valid
    printf("Valid\n");

    //Destruktor
    map_destructor(&test_maze);

    //Uzavreni file
    closeFile(pF);
    return 1;
}


// Funkce na pohyb podle pravidla prave ruky a vypsani souradnic do stdout
// U kazde funkce isborder musime z hodnot currentRow a currentCol odecist 1, kvuli indexaci
void rpath_move(Map *map, int currentRow, int currentCol, int crossed){

    // Vypsani prvni souradnice v bludisti
    printf("%d,%d\n",currentRow,currentCol);

    // Cyklus s podminkou... kdyz budeme stale v bludisti, tak cyklus pobezi
    while (currentRow > 0 && currentRow <= map->rows && currentCol > 0 && currentCol <= map->cols){

        /* Parita jednotlivych trojuhelniku v bludisti, 0 - \/, 1 - /\ */
        int parity = (currentRow+currentCol)%2;

        /* Pokud je orientace trojuhelniku /\ */
        if (parity == 1){
            // Pokud je prekrocena leva hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili
            if(crossed == 0){ 
                //Pokud neni spodni hranice, tak se posun dolu a nastav prekroceni (crossed) na vrchni hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                if(!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow+=1;
                    crossed = 2;
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili 
                } else if (!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                }
            // Pokud je prekrocena prava hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili
            } else if(crossed == 1){
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                if(!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                //Pokud neni spodni hranice, tak se posun dolu a nastav prekroceni (crossed) na vrchni hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow+=1;
                    crossed = 2;
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili 
                } else if (!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                }
            // Pokud je prekrocena spodni hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili 
            } else if(crossed == 2){
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili   
                if(!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1; 
                //Pokud neni spodni hranice, tak se posun dolu a nastav prekroceni (crossed) na vrchni hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow+=1;
                    crossed = 2;
                }
            }
        /* Pokud je orientace trojuhelniku \/ */
        } else if (parity == 0){
            // Pokud je prekrocena leva hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili 
            if(crossed == 0){
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                if(!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                //Pokud neni spodni hranice, tak se posun nahoru a nastav prekroceni (crossed) na spodni hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupil
                } else if (!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow-=1;
                    crossed = 2;
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                }
            // Pokud je prekrocena prava hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili 
            } else if(crossed == 1){ 
                //Pokud neni spodni hranice, tak se posun nahoru a nastav prekroceni (crossed) na spodni hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupil  
                if(!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow-=1;
                    crossed = 2;
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                }
            // Pokud je prekrocena vrchni hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili 
            } else if(crossed == 2){
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili   
                if(!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                //Pokud neni spodni hranice, tak se posun nahoru a nastav prekroceni (crossed) na spodni hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupil  
                } else if (!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow-=1;
                    crossed = 2;
                }
            }
        }

        // Vypisovani souradnic do stdout, pokud splnuji podminku
        if(currentRow > 0 && currentRow <= map->rows && currentCol > 0 && currentCol <= map->cols){
            printf("%d,%d\n",currentRow,currentCol);
        }

    }
}

//Pruchod bludistem podle pravidla prave ruky
void rpath(Map *map, int r, int c){
    // Funkce vlozi hodnotu 0-LEFT_BORDER, 1-RIGHT_BORDER a 2-TOP_BOTTOM_BORDER (makra) do promenne start_postion
    int start_position = start_border(map, r, c, RIGHT_RULE);

    // Vlozeni aktualnich hodnot do promennych
    int currentRow = r;
    int currentCol = c;

    /* Parita jednotlivych trojuhelniku v bludisti, 0 - \/, 1 - /\ */
    int parity = (currentRow+currentCol)%2;

    // Promenna, ktera nam rika, kterou hranici jsme prekrocili z pohledu aktualni bunky
    // 0-leva hranice, 1-prava hranice a 2-spodni nebo horni hranice 
    int crossed = 0;

    // Switch podle toho, kterou hranici mame zacinat
    switch (start_position){
    case LEFT_BORDER:{
        /* Pokud je orientace trojuhelniku \/, tak jsme prekrocili spodni nebo horni hranici*/
        if (parity == 0){
            crossed = 2;
            rpath_move(map, currentRow, currentCol, crossed);
        /* Pokud je orientace trojuhelniku /\, tak jsme prekrocili pravou hranici*/
        } else if (parity == 1){
            crossed = 1;
            rpath_move(map, currentRow, currentCol, crossed);
        }
        break;
    }
    
    case RIGHT_BORDER:{
        /* Pokud je orientace trojuhelniku \/, tak jsme prekrocili levou hranici*/
        if (parity == 0){
            crossed = 0;
            rpath_move(map, currentRow, currentCol, crossed);
        } else if (parity == 1) {
            /* Pokud je orientace trojuhelniku /\, tak jsme prekrocili spodni nebo horni hranici*/
            crossed = 2;
            rpath_move(map, currentRow, currentCol, crossed);
        }
        break;
    }

    case TOP_BOTTOM_BORDER:{
        /* Pokud je orientace trojuhelniku \/, tak jsme prekrocili pravou hranici*/
        if (parity == 0){
            crossed = 1;
            rpath_move(map, currentRow, currentCol, crossed);    
        } else if (parity == 1) {
            /* Pokud je orientace trojuhelniku /\, tak jsme prekrocili spodni nebo levou hranici*/
            crossed = 0;
            rpath_move(map, currentRow, currentCol, crossed);
        }
        break;
    }

    default:
        break;
    }
}

// Funkce na pohyb podle pravidla leve ruky a vypsani souradnic do stdout
// U kazde funkce isborder musime z hodnot currentRow a currentCol odecist 1, kvuli indexaci
void lpath_move(Map *map, int currentRow, int currentCol, int crossed){

    // Vypsani prvni souradnice v bludisti
    printf("%d,%d\n",currentRow,currentCol);

    // Cyklus s podminkou... kdyz budeme stale v bludisti, tak cyklus pobezi
    while (currentRow > 0 && currentRow <= map->rows && currentCol > 0 && currentCol <= map->cols){

        /* Parita jednotlivych trojuhelniku v bludisti, 0 - \/, 1 - /\ */
        int parity = (currentRow+currentCol)%2;

        /* Pokud je orientace trojuhelniku /\ */
        if (parity == 1){
            // Pokud je prekrocena leva hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili
            if(crossed == 0){ 
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                if(!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                //Pokud neni spodni hranice, tak se posun dolu a nastav prekroceni (crossed) na vrchni hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow+=1;
                    crossed = 2;
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                }
            // Pokud je prekrocena prava hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili
            } else if(crossed == 1){
                //Pokud neni spodni hranice, tak se posun dolu a nastav prekroceni (crossed) na vrchni hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili 
                if(!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow+=1;
                    crossed = 2;
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                }
            // Pokud je prekrocena spodni hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili
            } else if(crossed == 2){ 
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili  
                if(!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                //Pokud neni spodni hranice, tak se posun dolu a nastav prekroceni (crossed) na vrchni hranici (menici se parita, takze bude orientovan \/) z pohledu trojuhelniku do ktereho jsme prave vstoupili 
                } else if (!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow+=1;
                    crossed = 2;
                }
            }
        /* Pokud je orientace trojuhelniku \/ */
        } else if (parity == 0){
            // Pokud je prekrocena leva hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili
            if(crossed == 0){
                //Pokud neni horni hranice, tak se posun nahoru a nastav prekroceni (crossed) na spodni hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili 
                if(!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow-=1;
                    crossed = 2;
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                }
            // Pokud je prekrocena prava hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili
            } else if(crossed == 1){
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili   
                if(!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                //Pokud neni horni hranice, tak se posun nahoru a nastav prekroceni (crossed) na spodni hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow-=1;
                    crossed = 2;
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                }
            // Pokud je prekrocena vrchni hranice z pohledu trojuhelniku do ktereho jsme prave vstoupili 
            } else if(crossed == 2){
                //Pokud neni prava hranice, tak se posun doprava a nastav prekroceni (crossed) na levou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili   
                if(!isborder(map, currentRow-1, currentCol-1,RIGHT_BORDER)){
                    currentCol+=1;
                    crossed = 0;
                //Pokud neni leva hranice, tak se posun doleva a nastav prekroceni (crossed) na pravou hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,LEFT_BORDER)){
                    currentCol-=1;
                    crossed = 1;
                //Pokud neni horni hranice, tak se posun nahoru a nastav prekroceni (crossed) na spodni hranici (menici se parita, takze bude orientovan /\) z pohledu trojuhelniku do ktereho jsme prave vstoupili
                } else if (!isborder(map, currentRow-1, currentCol-1,TOP_BOTTOM_BORDER)){
                    currentRow-=1;
                    crossed = 2;
                }
            }  
        }

        // Vypisovani souradnic do stdout, pokud splnuji podminku
        if(currentRow > 0 && currentRow <= map->rows && currentCol > 0 && currentCol <= map->cols){
            printf("%d,%d\n",currentRow,currentCol);
        }
    }
}

// Pruchod bludistem podle pravidla leve ruky
void lpath(Map *map,int r, int c){
    // Funkce vlozi hodnotu 0-LEFT_BORDER, 1-RIGHT_BORDER a 2-TOP_BOTTOM_BORDER (makra) do promenne start_postion
    int start_position = start_border(map, r, c, LEFT_RULE);

    //Vlozeni aktualnich hodnot do promennych
    int currentRow = r;
    int currentCol = c;

    /* Parita jednotlivych trojuhelniku v bludisti, 0 - \/, 1 - /\ */
    int parity = (currentRow+currentCol)%2;

    // Promenna, ktera nam rika, kterou hranici jsme prekrocili z pohledu aktualni bunky
    // 0-leva hranice, 1-prava hranice a 2-spodni nebo horni hranice
    int crossed = 0;

    // Switch podle toho, kterou hranici mame zacinat
    switch (start_position){
    case LEFT_BORDER:{
        /* Pokud je orientace trojuhelniku \/, tak jsme prekrocili pravou hranici*/
        if (parity == 0){
            crossed = 1;
            lpath_move(map, currentRow, currentCol, crossed);
            /* Pokud je orientace trojuhelniku /\, tak jsme prekrocili spodni nebo horni hranici*/
        } else if (parity == 1){
            crossed = 2;
            lpath_move(map, currentRow, currentCol, crossed);
        }
        break;
    }
    
    case RIGHT_BORDER:{
        /* Pokud je orientace trojuhelniku \/, tak jsme prekrocili spodni nebo horni hranici hranici*/
        if (parity == 0){
            crossed = 2;
            lpath_move(map, currentRow, currentCol, crossed);
        } else if (parity == 1) {
            /* Pokud je orientace trojuhelniku /\, tak jsme prekrocili levou hranici*/
            crossed = 0;
            lpath_move(map, currentRow, currentCol, crossed);
        }
        break;
    }

    case TOP_BOTTOM_BORDER:{
        /* Pokud je orientace trojuhelniku \/, tak jsme prekrocili levou hranici*/
        if (parity == 0){
            crossed = 0; 
            lpath_move(map, currentRow, currentCol, crossed);   
        /* Pokud je orientace trojuhelniku /\, tak jsme prekrocili pravou hranici*/ 
        } else if (parity == 1) {
            crossed = 1; 
            lpath_move(map, currentRow, currentCol, crossed);
        }
        break;
    }

    default:
        break;
    }

}

// Funkce na prochazeni vsech predanych argumentu
void parse_args(char **arguments, int number_of_argument, Map *map){
    for(int cycles_of_arguments = 0; cycles_of_arguments < number_of_argument; cycles_of_arguments++){
        // Kontrola, zda argument odpovida "--help"
        if (strcmp(arguments[cycles_of_arguments], "--help") == 0){
            help();
        // Kontrola, zda argument odpovida "--test"
        } else if (strcmp(arguments[cycles_of_arguments], "--test") == 0) {
            test(arguments[cycles_of_arguments + 1]);
        // Kontrola, zda argument odpovida "--rpath"
        } else if (strcmp(arguments[cycles_of_arguments], "--rpath") == 0){
            //Argument hned za --rpath bude vlozen do promenne r 
            int r = atoi(arguments[cycles_of_arguments+1]);
            //Druhy argument hned za --rpath bude vlozen do promenne c 
            int c = atoi(arguments[cycles_of_arguments+2]);
            // Pokus load byl uspesny, tak volej funkci rpath, arguments[cycles_of_arguments+3] je soubor, ve kterem je zadane bludiste
            if (loadmaze(arguments[cycles_of_arguments + 3], map, r, c)) {
                rpath(map, r, c);
            }
        // Kontrola, zda argument odpovida "--lpath"
        } else if (strcmp(arguments[cycles_of_arguments], "--lpath") == 0){
            //Argument hned za --lpath bude vlozen do promenne r
            int r = atoi(arguments[cycles_of_arguments+1]);
            //Druhy argument hned za --lpath bude vlozen do promenne c 
            int c = atoi(arguments[cycles_of_arguments+2]);
            // Pokus load byl uspesny, tak volej funkci lpath, arguments[cycles_of_arguments+3] je soubor, ve kterem je zadane bludiste
            if (loadmaze(arguments[cycles_of_arguments + 3], map, r, c)) {
                lpath(map, r, c);
            }
        }
    }
}

int main(int argc, char *argv[]){
    //Inicializace mapy
    Map map;
    map.rows = 0;
    map.cols = 0;
    map.cells = NULL;

    //Pokud je zadano min nez 2 argumenty nebo vice nez 5 argumentu, tak error
    if (argc < 2 || argc > 5){
        fprintf(stderr,"Wrong number of arguments!\n");
    } else {
        //Volani funkce parse,args
        parse_args(argv, argc, &map);

        //Volani funkce na uvolneni pameti
        map_destructor(&map);
    }
    return 0;
}
