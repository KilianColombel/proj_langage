#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "automata.h"


void free_automata( Automata *automata ) {
    if (automata == NULL) return;

    free(automata->etat);
    free(automata->sigma);
    free(automata->etat_finaux);
    free(automata->transition);
    *automata = (Automata){0}; 
}

ErrorCode add_transition(Automata *automata, char start, char value, char end) {
    if (automata == NULL) {
        return ERROR_NULL_POINTER;
    }

    Transition tmp_transition = { start, value, end };

    Transition *tmp_transitions = realloc(automata->transition,(automata->transition_size + 1) * sizeof(Transition));

    if (tmp_transitions == NULL) {
        return ERROR_OUT_OF_MEMORY;
    }

    automata->transition = tmp_transitions;
    automata->transition[automata->transition_size++] = tmp_transition;

    return ERROR_NONE;
}


ErrorCode grammar_into_automata(Grammar *gram, Automata *automata) {

    /* --- Creation de l'automate --- */
    Automata tmp_automata = {0};

    /* --- Initialisation des element de base de la structure --- */

    /* -- Etats -- */
    char *tmp_etat = malloc(strlen(gram->non_terminals) + 2);
    if (tmp_etat == NULL) {
        free_automata(&tmp_automata);
        return ERROR_OUT_OF_MEMORY;
    }

    strcpy(tmp_etat, gram->non_terminals);
    tmp_etat[strlen(gram->non_terminals)] = FINAL_STATE;
    tmp_etat[strlen(gram->non_terminals) + 1] = '\0';

    tmp_automata.etat = tmp_etat;

    /* -- Etat initial -- */
    tmp_automata.etat_init = gram->start;

    /* -- Etat finaux -- */
    char *tmp_etat_finaux = malloc(2);
    if (tmp_etat_finaux == NULL) {
        free_automata(&tmp_automata);
        return ERROR_OUT_OF_MEMORY;
    }

    tmp_etat_finaux[0] = FINAL_STATE;
    tmp_etat_finaux[1] = '\0';

    for (size_t i = 0; i < gram->rules_size; i++) {
        if (gram->rules[i].left[0] == 'S' && gram->rules[i].right[0] == 'E') {
            free(tmp_etat_finaux);

            tmp_etat_finaux = malloc(3);
            if (tmp_etat_finaux == NULL) {
                free_automata(&tmp_automata);
                return ERROR_OUT_OF_MEMORY;
            }

            tmp_etat_finaux[0] = FINAL_STATE;
            tmp_etat_finaux[1] = 'S';
            tmp_etat_finaux[2] = '\0';

        }
    }

    tmp_automata.etat_finaux = tmp_etat_finaux;

    /* -- Alphabet -- */
    char *tmp_sigma;

    if (gram->terminals != NULL) {

        tmp_sigma = malloc(strlen(gram->terminals) + 1);

        if (tmp_sigma == NULL) {
            free_automata(&tmp_automata);
            return ERROR_OUT_OF_MEMORY;
        }

        strcpy(tmp_sigma, gram->terminals);
    }
    else {
        tmp_sigma = NULL;
    }

    tmp_automata.sigma = tmp_sigma;

    /* -- Transition -- */
    for (size_t i = 0; i < gram->rules_size; i++) {

        /* -- Ignorer le cas : S -> E -- */
        if (!(gram->rules[i].left[0] == 'S' && gram->rules[i].right[0] == 'E')) {

            /* -- Cas : X -> a <=> {X, a, q_f} -- */
            if(strlen(gram->rules[i].right) == 1) {
                /* - Construction des elements de la nouvelle transition - */
                char start = gram->rules[i].left[0];
                char value = gram->rules[i].right[0];
                char end = FINAL_STATE;
                
                if (add_transition(&tmp_automata, start, value, end) != ERROR_NONE) {
                    free_automata(&tmp_automata);
                    return ERROR_OUT_OF_MEMORY;
                }
            }

            /* -- Cas : X -> aY <=> {X, a, Y} -- */
            else {
                /* - Construction des elements de la nouvelle transition - */
                char start = gram->rules[i].left[0];
                char value = gram->rules[i].right[0];
                char end = gram->rules[i].right[1];

                if (add_transition(&tmp_automata, start, value, end) != ERROR_NONE) {
                    free_automata(&tmp_automata);
                    return ERROR_OUT_OF_MEMORY;
                }
                
            }
        }
    }

    *automata = tmp_automata;

    #ifdef DEBUG
        printf( "automata built from grammar:\n" );
        printf( "etats          : %s\n", automata->etat );
        printf( "etat initial   : %c\n", automata->etat_init );
        printf( "etats finaux   : %s\n", automata->etat_finaux );
        printf( "alphabet       : %s\n", automata->sigma ? automata->sigma : "(vide)" );
        for ( size_t i = 0; i < automata->transition_size; i++ ) {
            printf( "transition[%zu] : %c --%c--> %c\n", i,
                    automata->transition[i].start,
                    automata->transition[i].value,
                    automata->transition[i].end );
        }
    #endif

    return ERROR_NONE;
}

ErrorCode automata_to_dot(Automata *automata) {

    /* --- Création du fichier --- */
    FILE *f = fopen("test_files/affichage_automate/automata.dot", "w");
    if (f == NULL) {
        return ERROR_FILE_IO;
    }

    /* --- Ecriture dans le fichier dot --- */

    /* -- En-tete -- */
    fprintf(f, "digraph automate {\n");
    fprintf(f, "    rankdir=LR;\n");
    fprintf(f, "    node [shape=circle];\n");

    /* -- Ajoute des different etats -- */

    /* - Finaux - */
    for (size_t i = 0; i < strlen(automata->etat_finaux); i++) {
        fprintf(f, "    \"%c\" [shape=doublecircle];\n", automata->etat_finaux[i]);
    }
    fprintf(f, "    \"%c\" [label=\"q_f\"];\n", FINAL_STATE);

    /* - Initial - */
    fprintf(f, "    start [shape=point];\n");
    fprintf(f, "    start -> \"%c\";\n", automata->etat_init);

    /* - transition - */
    for (size_t i = 0; i < automata->transition_size; i++){

        /* Construction des element de la transition */
        char depart = automata->transition[i].start;
        char arrivee = automata->transition[i].end;
        char lettre = automata->transition[i].value;

        fprintf(f, "    \"%c\" -> \"%c\" [label=\"%c\"];\n", depart, arrivee, lettre);
    }

    /* -- FIN -- */
    fprintf(f, "}\n");

    fclose(f);

    int status = system("dot -Tpng test_files/affichage_automate/automata.dot -o test_files/affichage_automate/automata.png");
    if (status != 0) {
        fprintf(stderr,
            "\033[1;34m"                                                   
            "Impossible de générer l'image de l'automate : Graphviz n'est pas installé.\n"
            "Installez-le avec : sudo apt install graphviz\n"
            "\033[0m");                                                
    }

    return ERROR_NONE;
}

ErrorCode word_recognizer(Automata *automata, const char *word) {
    char * ens_courant = malloc(2);
    char * tmp_ens;
    bool recognize = false;

    if (ens_courant == NULL) {
        return ERROR_OUT_OF_MEMORY;
    }
    ens_courant[0] = automata->etat_init;
    ens_courant[1] = '\0';

    /* --- Longueur du mot --- */
    size_t len_word;

    /* -- Cas : mots vide => E -- */
    if (strcmp(word, "E") == 0) len_word = 0;
    else len_word = strlen(word);

    /* --- Parcourir le mots a tester ligne par ligne --- */
    for (size_t i = 0; i < len_word; i++) {

        tmp_ens = NULL;

        /* -- Verification que ens_courant n'est pas vide -- */
        if (ens_courant == NULL) {
            break;
        }

        /* --- Parcourir l'ensemble courant --- */
        for (size_t j = 0; j < strlen(ens_courant); j++) {

            /* --- Parcourir les etat de l'automate --- */
            for (size_t x = 0; x < automata->transition_size; x++) {

                /* --- Lettre reconnu --- */
                if (automata->transition[x].start == ens_courant[j] && automata->transition[x].value == word[i]) {

                    /* -- Teste si l'etat n'est pas deja present -- */
                    if (tmp_ens == NULL || strchr(tmp_ens, automata->transition[x].end) == NULL) {

                        /* - Camcule des longeur - */
                        size_t len;

                        if (tmp_ens != NULL) len = strlen(tmp_ens);
                        else len = 0;

                        /* - Ajoute de l'element - */
                        char *tmp = realloc(tmp_ens, len + 2);

                        if (tmp == NULL) {
                            free(ens_courant);
                            free(tmp_ens);
                            return ERROR_OUT_OF_MEMORY;
                        }

                        tmp_ens = tmp;

                        tmp_ens[len] = automata->transition[x].end;
                        tmp_ens[len + 1] = '\0';
                    }
                }
            }
        }

        /* -- Actualisation de l'ensemble courant -- */
        free(ens_courant);
        ens_courant = tmp_ens;
    }

    /* --- Teste de reconnaissance --- */
    const char * txt_recognize;

    if (ens_courant != NULL) {
        for (size_t k = 0; k < strlen(automata->etat_finaux); k++) {
            if (strchr(ens_courant, automata->etat_finaux[k]) != NULL) {
                recognize = true;
            }
        }
    }

    if (recognize) txt_recognize = "reconnu";
    else txt_recognize = "non reconnu";

    printf("Le mot \"%s\" est : %s\n", word, txt_recognize);

    free(ens_courant);
    return ERROR_NONE;
}