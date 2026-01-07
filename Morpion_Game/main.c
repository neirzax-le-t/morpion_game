#include <stdio.h>
#include <stdbool.h>

char board[3][3]; // Plateau 3x3 : chaque case contient ' ', 'x' ou '0'

/*
  initializeBoard :
  Remplit le plateau avec des espaces (' ') pour indiquer que toutes les cases sont vides.
*/
void initializeBoard(void) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' '; // Case vide
        }
    }
}

/*
  clearScreen :
  Efface l’écran du terminal (séquences ANSI).
  Remarque : cela dépend du terminal utilisé.
*/
void clearScreen(void) {
    printf("\033[H\033[J");
}

/*
  printBoard :
  Affiche le plateau avec des repères 1..3 pour les lignes et colonnes.
*/
void printBoard(void) {
    printf("    1   2   3\n");
    printf("1   %c | %c | %c\n", board[0][0], board[0][1], board[0][2]);
    printf("   -----------\n");
    printf("2   %c | %c | %c\n", board[1][0], board[1][1], board[1][2]);
    printf("   -----------\n");
    printf("3   %c | %c | %c\n", board[2][0], board[2][1], board[2][2]);
}

/*
  isGameOver :
  Retourne true si la partie est finie :
  - un joueur a 3 symboles alignés (ligne, colonne ou diagonale), OU
  - le plateau est plein (match nul).
  Sinon retourne false.
*/
bool isGameOver(void) {

    // Vérifier les lignes
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][0] == board[i][2]) {
            return true;
        }
    }

    // Vérifier les colonnes
    for (int j = 0; j < 3; j++) {
        if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[0][j] == board[2][j]) {
            return true;
        }
    }

    // Vérifier les diagonales
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[0][0] == board[2][2])
        return true;

    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[0][2] == board[2][0])
        return true;

    // Match nul : si une case est vide, la partie continue
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                return false;
            }
        }
    }

    return true; // Plateau plein et pas de gagnant => match nul
}

/*
  getWinner :
  Retourne :
  - 'x' ou '0' si un joueur a gagné,
  - ' ' (espace) s'il n’y a pas de gagnant.
*/
char getWinner(void)
{
    // Vérifier les lignes
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][0] == board[i][2]) {
            return board[i][0];
        }
    }

    // Vérifier les colonnes
    for (int j = 0; j < 3; j++) {
        if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[0][j] == board[2][j]) {
            return board[0][j];
        }
    }

    // Vérifier les diagonales
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[0][0] == board[2][2])
        return board[0][0];

    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[0][2] == board[2][0])
        return board[0][2];

    return ' '; // Pas de gagnant
}

/*
  main :
  Boucle de jeu :
  1) Affiche le plateau.
  2) Demande au joueur courant une ligne et une colonne (1..3).
  3) Vérifie que le coup est valide (dans le plateau + case libre).
  4) Place 'x' ou '0' et change de joueur.
  5) Si la partie est finie, affiche le résultat et s'arrête.
*/
int main(void) {
    initializeBoard();
    int currentPlayer = 1;

    while (1) {
        clearScreen();
        printf("État actuel du tableau :\n");
        printBoard();

        int row, col;
        printf("Joueur %d, veuillez entrer une ligne et une colonne : ", currentPlayer);

        // Lire deux entiers ; si la saisie n'est pas correcte, recommencer
        while (scanf("%d %d", &row, &col) != 2) {
            printf("Entrée invalide, essayez encore : ");
            while (getchar() != '\n');
        }

        // Vérifier limites + case vide
        if (row < 1 || row > 3 || col < 1 || col > 3 || board[row-1][col-1] != ' ') {
            printf("Mouvement impossible, veuillez réessayer.\n");
        } else {
            // Placer le symbole du joueur courant
            if (currentPlayer == 1) {
                board[row-1][col-1] = 'x';
                currentPlayer = 2;
            } else {
                board[row-1][col-1] = '0';
                currentPlayer = 1;
            }
        }

        // Fin de partie
        if (isGameOver()) {
            clearScreen();
            printf("Partie terminée !\n");
            printBoard();
            char winner = getWinner();
            if (winner != ' ') {
                printf("Joueur %c gagne !\n", winner);
            } else {
                printf("C'est un match nul.\n");
            }
            break;
        }
    }

    return 0;
}
