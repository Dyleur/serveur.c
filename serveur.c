#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <time.h>
#include "ipc_config.h"

// Fonction utilitaire pour afficher une ligne de séparation
void ligne_sep(int n) {
    for (int i = 0; i < n; i++) printf("─");
    printf("\n");
}

void envoyer_commande(int msg_id, int serveur_id, int commande_id, const char* commande, int type) {
    struct msg_buffer message;
    message.mtype = type;
    message.serveur_id = serveur_id;
    message.cmd_id = commande_id;
    strncpy(message.mtext, commande, sizeof(message.mtext) - 1);
    message.mtext[sizeof(message.mtext) - 1] = '\0';
    
    msgsnd(msg_id, &message, sizeof(message) - sizeof(long), 0);
}

int main() {
    key_t msg_key;
    int msg_id;
    int commande_counter = 1;

    FILE *f = fopen(MSG_KEY_SERV_TO_TAB, "a"); 
    if(f) fclose(f);
    
    msg_key = ftok(MSG_KEY_SERV_TO_TAB, PROJ_ID_MSG_SERV_TO_TAB);
    msg_id = msgget(msg_key, 0666 | IPC_CREAT);
    
    if (msg_id == -1) {
        perror("Erreur création file de messages");
        exit(1);
    }

    printf("\n=== TERMINAL SERVEUR MULTI-IDENTITÉ ===\n");

    while(1) {
        // 🔹 Demander l'identité du serveur à chaque fois
        int serveur_id;
        printf("\nEntrez l'ID du serveur (1-%d) : ", NB_SERVEURS);
        scanf("%d", &serveur_id);
        getchar(); // consomme le \n restant

        printf("\n");
        ligne_sep(50);
        printf("Options:\n");
        printf("(O) Nouvelle commande \n");
        printf("(M) Modifier commande \n"); 
        printf("(N) Quitter\n");
        printf("Choix : ");
        
        char choix = getchar();
        getchar(); // consomme le \n

        if(choix == 'N' || choix == 'n') break;

       
        char buffer[100];
        switch(choix) {
            case 'O': case 'o': {
                printf("\nPlats disponibles: ");
                for(int i = 0; i < MENU_SIZE; i++) {
                    printf("%s", menu[i]);
                    if(i < MENU_SIZE - 1) printf(", ");
                }
                printf("\nPlat : ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                
                envoyer_commande(msg_id, serveur_id, commande_counter, buffer, MSG_TYPE_COMMANDE);
                printf("→ Commande C_%d envoyée par S_%d\n", commande_counter, serveur_id);
                commande_counter++;
                break;
            }
                
            case 'M': case 'm': {
                printf("\nID commande à modifier : ");
                int mod_id;
                scanf("%d", &mod_id); 
                getchar();
                printf("Nouveau plat : ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';
                
                envoyer_commande(msg_id, serveur_id, mod_id, buffer, MSG_TYPE_MODIFIEE);
                printf(" Demande de modification de C_%d envoyée par S_%d\n", mod_id, serveur_id);
                break;
            }
        }
        
        if(choix == 'O' || choix == 'o' || choix == 'M' || choix == 'm') {
            printf("\nAppuyez sur Entrée...");
            getchar();
        }
    }

    printf("Terminal serveur fermé.\n");
    return 0;
}