#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#include <arpa/inet.h>

#define PORT 9998

typedef struct{
    struct in_addr addresse;
    char pseudo[256];
}Couple;

typedef struct{
    char code;
    char verif_beuip[5];
    char message[256];
}formatMessage;


struct sockaddr_in SockConf; /* pour les operation du serveur : mise a zero */


/* parametres :
        P[1] = pseudo
*/

int main(int N, char*P[])
{
    Couple tableCouple[255];
    int n_couple = 0;

    int sid, n;
    struct sockaddr_in Sock, BroadcastSock;
    socklen_t ls;
    formatMessage msg_envoi, msg_recu;

    if (N != 2) {
        fprintf(stderr, "Utilisation : %s votre_pseudo\n", P[0]);
        return 1;
    }

    /* creation du socket */
    if ((sid=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP)) < 0) {
        perror("socket");
        return(2);
    }
    /* initialisation de SockConf pour le bind */
    SockConf.sin_family = AF_INET;
    SockConf.sin_port = htons(PORT);

    /* activation du mode broadcast*/
    int activeBroadcast = 1;
    setsockopt(sid, SOL_SOCKET, SO_BROADCAST, &activeBroadcast, sizeof(activeBroadcast));

    if (bind(sid, (struct sockaddr *) &SockConf, sizeof(SockConf)) == -1) {
        perror("bind");
        return(3);
    }
    printf("Le serveur est attache au port %d !\n",PORT);

    /* init de BroadcastSock */
    memset(&BroadcastSock, 0, sizeof(BroadcastSock));
    BroadcastSock.sin_family = AF_INET;
    BroadcastSock.sin_port = htons(PORT);
    
    struct hostent* h;

    if(!(h = gethostbyname("192.168.88.255")))
    {
        perror("192.168.88.255");
        return(3);
    }

    bcopy(h->h_addr, &BroadcastSock.sin_addr, h->h_length);

    /* construction du message initial */
    msg_envoi.code = '1';
    memcpy(msg_envoi.verif_beuip, "BEUIP", 5);
    strncpy(msg_envoi.message, P[1], 256);

    sendto(sid, &msg_envoi, sizeof(msg_envoi), 0, (struct sockaddr *)&BroadcastSock, sizeof(BroadcastSock));

    for (;;) {
      ls = sizeof(Sock);
      /* on attend un message */
      if ((n=recvfrom(sid, &msg_recu, sizeof(formatMessage), 0,(struct sockaddr *)&Sock, &ls)) == -1)  perror("recvfrom");
      else {
        /* verification du message */
        if(!strncmp(msg_recu.verif_beuip, "BEUIP", 5))
        {
            printf("Message reçu : %s\n", msg_recu.message);
            if(msg_recu.code == '1')
            {
                int nouveau = 1;
                /* ajout dans la table */
                for(int i = 0; i < n_couple; i++)
                {
                    if(tableCouple[i].addresse.s_addr == Sock.sin_addr.s_addr) nouveau = 0;
                }

                if(nouveau && n_couple < 255)
                {
                    tableCouple[n_couple].addresse = Sock.sin_addr;
                    strncpy(tableCouple[n_couple].pseudo, msg_recu.message, 256);
                    printf("Contact ajouté : %s\n", tableCouple[n_couple].pseudo);
                    n_couple++;
                }

                /* ack */
                msg_envoi.code = '2';
                strncpy(msg_envoi.verif_beuip, msg_recu.verif_beuip, 5);
                strncpy(msg_envoi.message, msg_recu.message, 256);
                if(sendto(sid, &msg_envoi, sizeof(msg_envoi), MSG_CONFIRM, (struct sockaddr *)&Sock, ls) == -1) perror("send to");
            }
            
            else if (msg_recu.code == '2')
            {
                int nouveau = 1;
                /* ajout dans la table */
                for(int i = 0; i < n_couple; i++)
                {
                    if(tableCouple[i].addresse.s_addr == Sock.sin_addr.s_addr) nouveau = 0;
                }

                if(nouveau && n_couple < 255)
                {
                    tableCouple[n_couple].addresse = Sock.sin_addr;
                    strncpy(tableCouple[n_couple].pseudo, msg_recu.message, 256);
                    printf("Contact ajouté : %s\n", tableCouple[n_couple].pseudo);
                    n_couple++;
                }

                printf("Acquisition de %s\n", msg_recu.message);
            }
            
            else if (msg_recu.code == '3')
            {
                for(int i = 0; i < n_couple; i++){
                    printf("COUPLE\n%s - %s", tableCouple[i].pseudo, inet_ntoa(tableCouple[i].addresse));
                }
            }

            else if (msg_recu.code == '4') {
                char *pseudo_cible = msg_recu.message; 
                // Le message commence juste après le premier '\0' du pseudo
                char *texte = pseudo_cible + strlen(pseudo_cible) + 1;
                
                int trouve = -1;
                for (int i = 0; i < n_couple; i++) {
                    if (strcmp(tableCouple[i].pseudo, pseudo_cible) == 0) {
                        trouve = i;
                        break;
                    }
                }

                if (trouve != -1) {
                    formatMessage msg_relais;
                    msg_relais.code = '9';
                    memcpy(msg_relais.verif_beuip, "BEUIP", 5);
                    strncpy(msg_relais.message, texte, 256);

                    struct sockaddr_in dest_addr;
                    memset(&dest_addr, 0, sizeof(dest_addr));
                    dest_addr.sin_family = AF_INET;
                    dest_addr.sin_port = htons(PORT);
                    dest_addr.sin_addr = tableCouple[trouve].addresse;

                    sendto(sid, &msg_relais, sizeof(msg_relais), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
                    printf("Message de type '4' relayé vers %s (IP: %s)\n", pseudo_cible, inet_ntoa(dest_addr.sin_addr));
                } else {
                    printf("Erreur : Pseudo '%s' non trouvé dans la table.\n", pseudo_cible);
                }
            }

            else if (msg_recu.code == '9') {
                int index = -1;
                for (int i = 0; i < n_couple; i++) {
                    if (tableCouple[i].addresse.s_addr == Sock.sin_addr.s_addr) {
                        index = i;
                        break;
                    }
                }

                if (index != -1) {
                    printf("\n*** NOUVEAU MESSAGE de %s ***\n", tableCouple[index].pseudo);
                    printf("Contenu : %s\n***************************\n", msg_recu.message);
                } else {
                    printf("Message de type '9' reçu d'une IP inconnue (%s) : %s\n", 
                        inet_ntoa(Sock.sin_addr), msg_recu.message);
                }
            }
        }
        
      }
    }
    return 0;
}

