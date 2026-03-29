/*****
* Exemple de client UDP
* socket en mode non connecte
*****/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 9998
#define LBUF 256

char buf[LBUF+1];

typedef struct __attribute__((packed)) {
    char code;
    char verif_beuip[5];
    char message[256];
} formatMessage;

/* parametres :
        P[1] = ip serveur 
        P[2] = pseudo de la cible
        P[3] = message
*/
int main(int N, char*P[])
{
    int sid, n;
    struct hostent *h;
    struct sockaddr_in Sock;
    socklen_t ls = sizeof(Sock);
    formatMessage msg;

    if (N != 4) {
        fprintf(stderr,"Utilisation : %s nom_serveur port message\n", P[0]);
        return(1);
    }
    /* creation du socket */
    if ((sid=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP)) < 0) {
        perror("socket");
        return(2);
    }
    /* recuperation adresse du serveur */
    if (!(h=gethostbyname(P[1]))) {
        perror(P[1]);
        return(3);
    }
    bzero(&Sock,sizeof(Sock));
    Sock.sin_family = AF_INET;
    bcopy(h->h_addr,&Sock.sin_addr,h->h_length);
    Sock.sin_port = htons(PORT);

    msg.code = '4';
    memcpy(msg.verif_beuip, "BEUIP", 5);
    memset(msg.message, 0, 256);

    int len_pseudo = strlen(P[2]);
    memcpy(msg.message, P[2], len_pseudo);
    strncpy(msg.message + len_pseudo + 1, P[3], 255 - len_pseudo - 1);

    if (sendto(sid, &msg, sizeof(msg), 0, (struct sockaddr *)&Sock, sizeof(Sock)) == -1) {
        perror("sendto");
        return 4;
    }
    
    memset(buf, 0, sizeof(buf));
    if ((n = recvfrom(sid,(void*)buf,LBUF,0,(struct sockaddr *)&Sock,&ls)) == -1) perror("recvfrom");
    buf[n] = '\0';

    printf("Serveur a répondu : %s\n", buf);
    printf("Envoi OK !\n");
    return 0;
}