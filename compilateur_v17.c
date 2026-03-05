#include<stdio.h>
#include<string.h>
#include<stdlib.h>

FILE *f_erreur;  // Fichier global pour les erreurs 

typedef struct element
{
    int longueur;
    char mot[10];
    int ligne;
    struct element* next;
}element;

typedef struct variable
{
    char identificateur;
    char type[10];
    struct variable* next; 
}variable;

/*------------la fonction qui cree une node element ----------*/
element *creer_list_mot(){
    element *L;
    L = (element*) malloc (sizeof (element));

    if (L == NULL)
    {
        fprintf(f_erreur, "Erreur d'allocation memoire\n");
        return NULL;
    }

    L->next = NULL;
    
    return L;
}

/*--------fonction qui insere une node element a la file---------*/
element *inserer(element *L, int longueur, char mot[10], int ligne) {
    
    element *N = creer_list_mot();
    if (N == NULL)
        return L;
    
    strcpy(N->mot, mot);
    N->ligne = ligne;
    N->longueur = longueur;
    N->next = NULL;

    if (L == NULL) {
        return N; 
    }

    element *i = L;
    while (i->next != NULL)
        i = i->next;

    i->next = N;
    return L;
    
}

/*----fonction qui cree une node variable-----*/
variable *creer_variable() {
    variable *L;
    L = (variable*) malloc (sizeof (variable));

    if (L == NULL)
    {
        fprintf(f_erreur, "Erreur d'allocation memoire\n");
        return NULL;
    }

    L->next = NULL;
    
    return L;
}

/*---inserer une variable dans la liste des variables---*/
variable *inserer_var(variable *L, char identif, char type_var[10]) {
    
    variable *N = creer_variable();
    if (N == NULL)
        return L;
    
    N->identificateur = identif;
    strcpy(N->type, type_var);
    N->next = NULL;

    if (L == NULL) {
        return N; 
    }

    variable *i = L;
    while (i->next != NULL)
        i = i->next;

    i->next = N;
    return L;
    
}

/*-----fonction qui regarde si une variable existe-----*/
int existe(variable *list, char var) {
    variable *i = list;

    if (list == NULL)   
        return 0;
    
    while (i != NULL) {

        if (var == i->identificateur)    // return 1 s'il existe sinon 0
            return 1;

        i = i->next;
    }
    return 0;
}

/*-------La fonction qui met les mot d'un fichier en une liste chainee.-------*/
element* met_sur_list(const char* fichier) {
    FILE* f = fopen(fichier, "r");
    if (f == NULL) {
        fprintf(f_erreur, "Le fichier est vide !");
        return NULL;
    }

    element* list = NULL;
    int longueur = 0;
    char mot[10];
    int ligne = 1;
    int c;
    while (1)
    {
        c = fgetc(f);

        if ((c == ' ' || c == '\n' || c == ';' || c == '(' || c == ')' || c == ':' || c == '<' || c == '>' ||
             c == '=' || c == '+' || c == '-' || c == '*' || c == '/' || c == ',' || c == EOF) && (longueur != 0) ) {

            mot[longueur] = '\0';
            list = inserer(list, longueur, mot, ligne); // s'il y a ; , / = etc et longueur >1 il stock le mot  
            longueur = 0;
        
        } else if (c != ' ' && c != '\n' && c != ';' && c != '(' && c != ')' && c != ':' && 
                   c != '=' && c != '+' && c != '-' && c != ',' && c != '*' && c != '/' && c != '<' && c != '>') { 

            mot[longueur] = c; 
            longueur++; // s'il y a ; , / = etc et longueur >1 il stock le caratere dans le mot 
        }

        if (c == ';')   // s'il troubve un caractere comme les suivants il le stock tout seul
            list = inserer(list, 1, ";", ligne);
        
        if (c == '(')
            list = inserer(list, 1, "(", ligne);
        
        if (c == ')')
            list = inserer(list, 1, ")", ligne);
        
        if (c == ':')
            list = inserer(list, 1, ":", ligne);
        
        if (c == '=')
            list = inserer(list, 1, "=", ligne);
        
        if (c == '+')
            list = inserer(list, 1, "+", ligne);
        
        if (c == '-')
            list = inserer(list, 1, "-", ligne);
        
        if (c == '*')
            list = inserer(list, 1, "*", ligne);
        
        if (c == '/')
            list = inserer(list, 1, "/", ligne);

        if (c == ',')
            list = inserer(list, 1, ",", ligne);

        if (c == '<'){  // pour savoir si '<' ou '<<'
            int suivant = fgetc(f);
            if (suivant == '<')
                list = inserer(list, 2, "<<", ligne);
            else {
                list = inserer(list, 1, "<", ligne);
                ungetc(suivant, f);
            }
        }
        if (c == '>'){
            int suivant = fgetc(f);
            if (suivant == '>')
                list = inserer(list, 2, ">>", ligne);
            else{
                list = inserer(list, 1, ">", ligne);
                ungetc(suivant, f);
            }
        }
        if (c == '\n')
            ligne++;
        
        if (c == EOF)
            break;
    }
    
    fclose(f);
    return list;
}

/*-----Fonction pour vérifier si un mot est un nombre-----*/
int est_nombre(char mot[]) {
    int i = 0;
    
    // verifier le signe au debut
    if (mot[0] == '+' || mot[0] == '-')
        i = 1;
    
    // verifier si tous les caracteres sont des chiffres
    int point = 0;
    while (mot[i] != '\0') {
        if (mot[i] == '.') {
            if (point) // Deux points dans le nombre
                return 0;
            point = 1;
        } else if (mot[i] < '0' || mot[i] > '9') {
            return 0; // Pas un chiffre
        }
        i++;
    }
    
    return (i > 0); // Retourne 1 si c'est un nombre valide
}

/*-----L'analyse lexicale------*/
void Analyse_lexic(const char* fichier) {

    element *list = met_sur_list(fichier);
    element *dict = met_sur_list("dictionnaire.txt");

    element *p, *d;
    int trouve, test = 0; 
    // trouve pour voir si le mot existe ou pas, test pour connaitre s'il faut ignorer le mot 

    if (list == NULL || dict == NULL) {
        fprintf(f_erreur, "Erreur : liste ou dictionnaire vide\n");
        return;
    }

    /* boucle sur les mots du fichier */
    for (p = list; p != NULL; p = p->next) {

        trouve = 0;

        if (strcmp(p->mot, "(") == 0) {
            test++;
        }
        
        if (strcmp(p->mot, ")") == 0) {
            test--;
        }

        if (test  || p->longueur == 1 ||est_nombre(p->mot))
            continue;

        /* boucle sur le dictionnaire */
        for (d = dict; d != NULL; d = d->next) {

            if (strcmp(p->mot, d->mot) == 0) {
                trouve = 1;
                break;
            }
        }

        /* si le mot n'existe pas */
        if (!trouve) {
            fprintf(f_erreur, "Erreur ligne %d: Le mot '%s' est incorrect !\n", p->ligne, p->mot);
        }
    }
    fprintf(f_erreur, "======Analyse lexiquale est terminee=======\n");
}

/*-----La fonction qui guide l'analyse syntaxique------*/
int control(element *elem_actuel) {
    if (elem_actuel == NULL)
        return -1;
        
    if (strcmp(elem_actuel->mot, "variable") == 0)
        return 2;
    else if (strcmp(elem_actuel->mot, "si") == 0)
        return 3;
    else if (strcmp(elem_actuel->mot, "lire") == 0)
        return 4;
    else if (strcmp(elem_actuel->mot, "ecrire") == 0)
        return 5;
    else if (strcmp(elem_actuel->mot, "fin") == 0)
        return 6;
    else if (strcmp(elem_actuel->mot, "alors") == 0)
        return 7;
    else if (strcmp(elem_actuel->mot, "finsi") == 0)
        return 8;
    else if (strcmp(elem_actuel->mot, "sinon") == 0)
        return 9;
    else   
        return 0;
}

/*-----L'analyse syntaxique------*/
void analyse_syntaxique(const char* fichier) {

    element *elem_actuel = met_sur_list(fichier);
    variable *list_variable = NULL;
    
    if (elem_actuel == NULL) {
        fprintf(f_erreur, "Erreur: fichier vide\n");
        return;
    }

    if (strcmp(elem_actuel->mot, "debut") != 0) {       // verifier que le programme commence par "debut"
        fprintf(f_erreur, "Erreur ligne %d: le code doit commencer par 'debut'\n", elem_actuel->ligne);
        return;
    }

    elem_actuel = elem_actuel->next;
    
    while (elem_actuel != NULL) {        
        switch (control(elem_actuel))
        {
        case 2: // variable identificateur : type;
            {
                int ligne_debut = elem_actuel->ligne;
                elem_actuel = elem_actuel->next;

                if (elem_actuel == NULL) {// verifier l'identificateur
                    fprintf(f_erreur, "Erreur ligne %d: identificateur manquant apres 'variable'\n", ligne_debut);
                    return;
                }

                if (elem_actuel->longueur != 1) {  //1 caractere
                    fprintf(f_erreur, "Erreur ligne %d: l'identificateur '%s' doit etre un seul caractere\n", elem_actuel->ligne, elem_actuel->mot);
                    return;
                }
                
                char var_identif = elem_actuel->mot[0];
                elem_actuel = elem_actuel->next;
                
                if (elem_actuel == NULL || strcmp(elem_actuel->mot, ":") != 0) { // verifier ":"
                    fprintf(f_erreur, "Erreur ligne %d: ':' attendu apres l'identificateur '%c'\n", ligne_debut, var_identif);
                    return;
                }
                
                elem_actuel = elem_actuel->next;
                
                if (elem_actuel == NULL) { // verifier le type
                    fprintf(f_erreur, "Erreur ligne %d: type manquant pour la variable '%c'\n", ligne_debut, var_identif);
                    return;
                }
                
                elem_actuel = elem_actuel->next;
                
                if (elem_actuel == NULL || strcmp(elem_actuel->mot, ";") != 0) {    // verifier ";"
                    fprintf(f_erreur, "Erreur ligne %d: ';' manquant apres la declaration de '%c'\n", ligne_debut, var_identif);
                    return;
                }
                
                elem_actuel = elem_actuel->next;
            }
            break;
    
        case 4: // lire(variable);
            {
                int ligne_debut = elem_actuel->ligne;
                elem_actuel = elem_actuel->next;
                
                if (elem_actuel == NULL || strcmp(elem_actuel->mot, "(") != 0) {    // verifier "("
                    fprintf(f_erreur, "Erreur ligne %d: '(' attendu apres 'lire'\n", ligne_debut);
                    return;
                }
                
                elem_actuel = elem_actuel->next;
                
                if (elem_actuel == NULL || elem_actuel->longueur != 1) { // Lire le nom de la variable
                    fprintf(f_erreur, "Erreur ligne %d: variable attendue dans 'lire' et doit etre un seul caractere\n", ligne_debut);
                    return;
                }
                
                elem_actuel = elem_actuel->next;
                
                if (elem_actuel != NULL && strcmp(elem_actuel->mot, ")") == 0)  // verifier ")"
                    elem_actuel = elem_actuel->next;
                
                if (elem_actuel == NULL || strcmp(elem_actuel->mot, ";") != 0) {    // verifier ";"
                    fprintf(f_erreur, "Erreur ligne %d: ';' manquant apres 'lire'\n", ligne_debut);
                    return;
                }
                
                elem_actuel = elem_actuel->next;
            }
            break;

        case 5: // ecrire(element1, <<message1>>, element2, ...);
            {
                int ligne_debut = elem_actuel->ligne;
                elem_actuel = elem_actuel->next;

                if (elem_actuel == NULL || strcmp(elem_actuel->mot, "(") != 0) {    // verifier "("
                    fprintf(f_erreur, "Erreur ligne %d: '(' attendu apres 'ecrire'\n", ligne_debut);
                    return;
                }

                elem_actuel = elem_actuel->next;
        
                while (1) { // Boucle pour gerer plusieurs elements separes par des virgules
                    if (elem_actuel == NULL) {
                        fprintf(f_erreur, "\nErreur ligne %d: element attendu dans 'ecrire'\n", ligne_debut);
                        return;
                    }
            
                    // verifier si c'est un message avec << >>
                    if (strcmp(elem_actuel->mot, "<<") == 0) {
                        while (strcmp(elem_actuel->mot, ">>") != 0) // pour passe les mots du message 
                            elem_actuel = elem_actuel->next;
                
                        elem_actuel = elem_actuel->next; // sauter >>
                
                    } else if (elem_actuel->longueur == 1) { // verifier si c'est un variable
                        elem_actuel = elem_actuel->next;
                    }else{
                        fprintf(f_erreur, "\nErreur ligne %d: '%s', langueur du variable (langueur = 1) ou '<<' attandue \n",ligne_debut, elem_actuel->mot);
                        return;
                    }

                    if (elem_actuel == NULL) {      // verifier si c'est la fin ou s'il y a une virgule
                        fprintf(f_erreur, "\nErreur ligne %d: ')' attendu\n", ligne_debut);
                        return;
                    }
            
                    if (strcmp(elem_actuel->mot, ")") == 0) {
                        break;
                    } else if (strcmp(elem_actuel->mot, ",") == 0) {    // Il y a un autre element apres la virgule
                        elem_actuel = elem_actuel->next;
                    } else {
                        fprintf(f_erreur, "\nErreur ligne %d: ',' ou ')' attendu, mais '%s' trouve\n", ligne_debut, elem_actuel->mot);
                    return;
                    }
                }
        
                elem_actuel = elem_actuel->next;

                if (elem_actuel == NULL || strcmp(elem_actuel->mot, ";") != 0) {    // verifier ";"
                    fprintf(f_erreur, "Erreur ligne %d: ';' manquant apres 'ecrire'\n", ligne_debut);
                    return;
                }

                elem_actuel = elem_actuel->next;
            }
        break;
            
        case 3: // si condition alors instruction 
            {
                int ligne_debut = elem_actuel->ligne;
                fprintf(f_erreur, "Instruction 'si' detectee a la ligne %d\n", ligne_debut);
                elem_actuel = elem_actuel->next;

                if (elem_actuel == NULL && strcmp(elem_actuel->mot, "alors") == 0) {  // Lire la condition 
                    fprintf(f_erreur, "Erreur ligne %d: condition manquante apres 'si'\n", ligne_debut);
                    return;
                }
                
                while (elem_actuel != NULL && strcmp(elem_actuel->mot, "alors") != 0) { // la condition
                    elem_actuel = elem_actuel->next;
                }
                
                if (elem_actuel == NULL || strcmp(elem_actuel->mot, "alors") != 0) {
                    fprintf(f_erreur, "Erreur ligne %d: 'alors' attendu apres la condition\n", ligne_debut);
                    return;
                }
                
                elem_actuel = elem_actuel->next;
                
                while (elem_actuel != NULL && strcmp(elem_actuel->mot, "finsi") != 0 && 
                       strcmp(elem_actuel->mot, "sinon") != 0) {    // l'istruction  
                    elem_actuel = elem_actuel->next;
                }
                
                if (elem_actuel == NULL) {
                    fprintf(f_erreur, "Erreur ligne %d: 'finsi' ou 'sinon' attendu\n", ligne_debut);
                    return;
                }
                
                if (strcmp(elem_actuel->mot, "sinon") == 0) {
                    elem_actuel = elem_actuel->next;
                    
                    while (elem_actuel != NULL && strcmp(elem_actuel->mot, "finsi") != 0) {
                        elem_actuel = elem_actuel->next;
                    }
                    
                    if (elem_actuel == NULL || strcmp(elem_actuel->mot, "finsi") != 0) {
                        fprintf(f_erreur, "Erreur ligne %d: 'finsi' attendu apres 'sinon'\n", ligne_debut);
                        return;
                    }
                }
                
                elem_actuel = elem_actuel->next;
            }
            break;
            
        case 6: // fin
            fprintf(f_erreur, "'fin' a la ligne %d\n", elem_actuel->ligne);
            fprintf(f_erreur, "\n=== Analyse syntaxique terminee avec succes ===\n");
            return;
            
        case 0: // affectation
            {
                if (elem_actuel->longueur == 1) {   // verifier la syntaxe de variable longueur <2
                    int ligne_debut = elem_actuel->ligne;
                    char var = elem_actuel->mot[0];

                    elem_actuel = elem_actuel->next;
                    
                    if (elem_actuel != NULL && strcmp(elem_actuel->mot, "=") == 0) {
                        elem_actuel = elem_actuel->next;
                        
                        // Lire l'expression (variable ou nombre)
                        if (elem_actuel == NULL) {
                            fprintf(f_erreur, "Erreur ligne %d: expression manquante apres '=' dans l'affectation de '%c'\n", ligne_debut, var);
                            return;
                        }
                        
                        fprintf(f_erreur, "Affectation '%c = %s", var, elem_actuel->mot);
                        elem_actuel = elem_actuel->next;
                        
                        while (elem_actuel != NULL && strcmp(elem_actuel->mot, ";") != 0) {
                            if (strcmp(elem_actuel->mot, "+") == 0 || 
                                strcmp(elem_actuel->mot, "-") == 0 ||
                                strcmp(elem_actuel->mot, "*") == 0 ||
                                strcmp(elem_actuel->mot, "/") == 0) {
                                elem_actuel = elem_actuel->next;
                                
                                if (elem_actuel == NULL || strcmp(elem_actuel->mot, ";") == 0) {
                                    fprintf(f_erreur, "\nErreur ligne %d: operande manquant apres l'operateur\n", ligne_debut);
                                    return;
                                }
                                
                                if (elem_actuel->longueur != 1) {   // verifier syntaxe de 2eme variable
                                    fprintf(f_erreur, "\nErreur ligne %d: la variable '%s' utilisee dans l'expression n'ets pas valide\n", elem_actuel->ligne, elem_actuel->mot);
                                    return;
                                }
                                
                                elem_actuel = elem_actuel->next;
                            } else {
                                break;
                            }
                        }
                                                
                        if (elem_actuel == NULL || strcmp(elem_actuel->mot, ";") != 0) {
                            fprintf(f_erreur, "Erreur ligne %d: ';' manquant apres l'affectation de '%c'\n", ligne_debut, var);
                            return;
                        }
                        
                        elem_actuel = elem_actuel->next;
                    } else {
                        fprintf(f_erreur, "Ligne %d: mot non reconnu '%c'\n", ligne_debut, var);
                        if (elem_actuel != NULL) elem_actuel = elem_actuel->next;
                    }
                } else {
                    fprintf(f_erreur, "Ligne %d: mot non reconnu '%s'\n", elem_actuel->ligne, elem_actuel->mot);
                    elem_actuel = elem_actuel->next;
                }
            }
            break;
            
        default:
            elem_actuel = elem_actuel->next;
            break;
        }
    }
    
    fprintf(f_erreur, "Erreur: le programme doit se terminer par 'fin'\n");
}

/*-----Fonction pour obtenir le type d'une variable-----*/
char* type_variable(variable *list, char var) {
    variable *i = list;
    while (i != NULL) {
        if (var == i->identificateur)
            return i->type;
        i = i->next;
    }
    return NULL;
}

/*-----Fonction pour vérifier si une expression est un entier-----*/
int est_entier(char mot[]) {
    int i = 0;
    
    if (mot[0] == '+' || mot[0] == '-')
        i = 1;
    
    while (mot[i] != '\0') {
        if (mot[i] < '0' || mot[i] > '9') {
            return 0;
        }
        i++;
    }
    
    return (i > 0);
}

/*-----Fonction pour vérifier si une expression est un flottant-----*/
int est_flottant(char mot[]) {
    return est_nombre(mot) && !est_entier(mot);
}

/*-----Fonction pour verifier si c'est un opérateur-----*/
int est_operateur(char mot[]) {
    if (mot[1] != '\0')  // Plus d'un caractère
        return 0;
    
    char c = mot[0];
    return (c == '+' || c == '-' || c == '*' || c == '/' || 
            c == '=' || c == '<' || c == '>' || c == ',' || 
            c == '(' || c == ')' || c == ':' || c == ';');
}

/*-----L'analyse semantique-----*/
void analyse_semantique(const char* fichier) {
    element *elem_actuel = met_sur_list(fichier);
    variable *list_variable = NULL;
    int nb_erreurs = 0;
    
    if (elem_actuel == NULL) {
        fprintf(f_erreur, "Erreur: fichier vide\n");
        return;
    }

    fprintf(f_erreur, "\n==========ANALYSE SEMANTIQUE==========\n");

    elem_actuel = elem_actuel->next; 
    
    while (elem_actuel != NULL) {
        int ctrl = control(elem_actuel);
        
        if (ctrl == 2) {        // declaration            
            elem_actuel = elem_actuel->next;
            char var_identif = elem_actuel->mot[0];
            int ligne = elem_actuel->ligne;
            if (existe(list_variable, var_identif)) {   // verifier double declaration
                fprintf(f_erreur, " Erreur semantique ligne %d \n", ligne);
                fprintf(f_erreur, " Double declaration de la variable '%c'\n\n", var_identif);
                nb_erreurs++;
            }
            
            elem_actuel = elem_actuel->next; 
            elem_actuel = elem_actuel->next; // Sauter ":"
            
            if (!existe(list_variable, var_identif)) {  // stocker le variable
                list_variable = inserer_var(list_variable, var_identif, elem_actuel->mot);
                fprintf(f_erreur, "Variable '%c' de type '%s' declaree (ligne %d)\n", var_identif, elem_actuel->mot, ligne);
            }

            while (elem_actuel != NULL && strcmp(elem_actuel->mot, ";") != 0) {
                elem_actuel = elem_actuel->next;
            }
            elem_actuel = elem_actuel->next; 
            
        } else if (ctrl == 4) { // lire(variable);
            
            int ligne = elem_actuel->ligne;
            elem_actuel = elem_actuel->next; 
            elem_actuel = elem_actuel->next; 
            
            if (elem_actuel != NULL && elem_actuel->longueur == 1 && !est_operateur(elem_actuel->mot)) {
                char var = elem_actuel->mot[0];
                
                if (!existe(list_variable, var)) {
                    fprintf(f_erreur, " Erreur semantique ligne %d \n", ligne);
                    fprintf(f_erreur, " Variable non declaree dans 'lire': '%c'\n", var);
                    fprintf(f_erreur, " Code: lire(%c);\n", var);
                    fprintf(f_erreur, " La variable '%c' doit etre declaree avant utilisation\n", var);
                    fprintf(f_erreur, "\n\n");
                    nb_erreurs++;
                }
            }
            
            while (elem_actuel != NULL && strcmp(elem_actuel->mot, ";") != 0) {
                elem_actuel = elem_actuel->next;
            }
            elem_actuel = elem_actuel->next; 
            
        } else if (ctrl == 5) { //ecrire(x);            
            int ligne = elem_actuel->ligne;
            elem_actuel = elem_actuel->next; 
            elem_actuel = elem_actuel->next; 
            
            while (elem_actuel != NULL && strcmp(elem_actuel->mot, ")") != 0) {
                
                if (strcmp(elem_actuel->mot, "<<") == 0) { // Aller ver ">>"
                    while (elem_actuel != NULL && strcmp(elem_actuel->mot, ">>") != 0) {
                        elem_actuel = elem_actuel->next;
                    }
                    if (elem_actuel != NULL)
                        elem_actuel = elem_actuel->next; // Sauter ">>"
                        
                } else if (strcmp(elem_actuel->mot, ",") == 0) {
                    elem_actuel = elem_actuel->next;
                    
                } else if (elem_actuel->longueur == 1 && !est_nombre(elem_actuel->mot) && !est_operateur(elem_actuel->mot)) { // un variable
                    char var = elem_actuel->mot[0];
                    
                    if (!existe(list_variable, var)) {
                        fprintf(f_erreur, " Erreur semantique ligne %d \n", ligne);
                        fprintf(f_erreur, " Variable non declaree dans 'ecrire': '%c'\n", var);
                        fprintf(f_erreur, " La variable '%c' doit etre declaree avant utilisation\n\n", var);
                        nb_erreurs++;
                    }
                    elem_actuel = elem_actuel->next;
                    
                } else {
                    // Nombre ou autre, sauter
                    elem_actuel = elem_actuel->next;
                }
            }
            
            while (elem_actuel != NULL && strcmp(elem_actuel->mot, ";") != 0) {
                elem_actuel = elem_actuel->next;
            }
            if (elem_actuel != NULL)
                elem_actuel = elem_actuel->next; 
            
        } else if (ctrl == 0 && elem_actuel->longueur == 1 && !est_nombre(elem_actuel->mot) && !est_operateur(elem_actuel->mot)) {      // affectation            
            char var = elem_actuel->mot[0];
            int ligne = elem_actuel->ligne;
            
            if (!existe(list_variable, var)) {
                fprintf(f_erreur, "Erreur semantique ligne %d \n", ligne);
                fprintf(f_erreur, "Variable non declaree: '%c'\n", var);
                
                element *temp = elem_actuel;  // afficher l'espression
                fprintf(f_erreur, " Code: %c = ", var);
                temp = temp->next; 
                temp = temp->next; 
                while (temp != NULL && strcmp(temp->mot, ";") != 0) {
                    fprintf(f_erreur, "%s ", temp->mot);
                    temp = temp->next;
                }
                fprintf(f_erreur, ";\n");
                fprintf(f_erreur, " La variable '%c' doit etre declaree avant utilisation\n\n", var);
                nb_erreurs++;
                
                while (elem_actuel != NULL && strcmp(elem_actuel->mot, ";") != 0) {
                    elem_actuel = elem_actuel->next;
                }
                if (elem_actuel != NULL)
                    elem_actuel = elem_actuel->next;
                continue;
            }
            
            char* type_var = type_variable(list_variable, var);
            
            elem_actuel = elem_actuel->next; 
            elem_actuel = elem_actuel->next; 
            
            int type_expression = 1; // 1=entier, 2=flottant
            element *debut_expr = elem_actuel;
            int erreur_var = 0;
            int division_par_zero = 0;
            
            while (elem_actuel != NULL && strcmp(elem_actuel->mot, ";") != 0) {
                if (strcmp(elem_actuel->mot, "/") == 0) {   // verifier division par 0
                    element *suivant = elem_actuel->next;
                    if (suivant != NULL && strcmp(suivant->mot, "0") == 0) {
                        if (!division_par_zero) {
                            printf("Erreur semantique ligne %d \n", ligne);
                            printf(" Division par zero detectee\n");
                            printf(" Code: %c = ", var);
                            element *temp = debut_expr;
                            while (temp != NULL && strcmp(temp->mot, ";") != 0) {
                                printf("%s ", temp->mot);
                                temp = temp->next;
                            }
                            printf(";\n");
                            printf(" La division par zero n'est pas permise\n\n");
                            division_par_zero = 1;
                            nb_erreurs++;
                        }
                    }
                }
                
                if (est_flottant(elem_actuel->mot)) { // Si c'est un nombre flottant
                    type_expression = 2;
                }
                if (elem_actuel->longueur == 1 && !est_nombre(elem_actuel->mot) && !est_operateur(elem_actuel->mot)) {
                    char var_expr = elem_actuel->mot[0];    // Si c'est une variable
                    
                    if (!existe(list_variable, var_expr)) {
                        if (!erreur_var) {
                            fprintf(f_erreur, "Erreur semantique ligne %d \n", ligne);
                            fprintf(f_erreur, " Variable non declaree dans l'expression: '%c'\n", var_expr);
                            fprintf(f_erreur, " Code: %c = ", var);
                            element *temp = debut_expr;
                            while (temp != NULL && strcmp(temp->mot, ";") != 0) {
                                fprintf(f_erreur, "%s ", temp->mot);
                                temp = temp->next;
                            }
                            fprintf(f_erreur, ";\n\n");
                            erreur_var = 1;
                            nb_erreurs++;
                        }
                    } else {
                        char* type_var_expr = type_variable(list_variable, var_expr);
                        if (strcmp(type_var_expr, "flottant") == 0) {
                            type_expression = 2;
                        }
                    }
                }
                
                elem_actuel = elem_actuel->next;
            }
            
            if (strcmp(type_var, "entier") == 0 && type_expression == 2) {      // campatibilite ses types
                fprintf(f_erreur, "Erreur semantique ligne %d \n", ligne);
                fprintf(f_erreur, "Incompatibilite de type pour '%c'\n", var);
                fprintf(f_erreur, "Type attendu: entier\n");
                fprintf(f_erreur, "Type de l'expression: flottant\n\n");
                nb_erreurs++;
            }
            
            if (elem_actuel != NULL)
                elem_actuel = elem_actuel->next; // Sauter ";"
            
        } else {
            elem_actuel = elem_actuel->next;
        }
    }
    
    fprintf(f_erreur, "==============ANALYSE SEMANTIQUE TERMINEE===============\n\n");
    fprintf(f_erreur, "\tNombre d'erreurs: %-2d\n", nb_erreurs);
}

int main() {
    f_erreur = fopen("erreur.txt", "w");
    if (f_erreur == NULL) {
        printf("Erreur: impossible de creer le fichier erreur.txt\n");
        return 1;
    }
    
    Analyse_lexic("fichierd2.txt");
    analyse_syntaxique("fichierd2.txt");
    analyse_semantique("fichierd2.txt");
    
    fclose(f_erreur);
    return 0;
}