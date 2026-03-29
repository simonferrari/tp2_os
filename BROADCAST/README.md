Architecture pour effectuer du broadcast sur un serveur local.

Le fichier servbeuip.c initialise le serveur qui va partager l'information à tous les broadcaster, et aussi agir en tant que broadcaster. Il faut lancer l'executable avec le nom du client a qui appartient le serveur.

Selon les codes qu'il recoit dans le message du protocole il effectue différentes actions :

- 1 : Initialisation d'une connexion avec un client
- 2 : ACK vers un client
- 3 : Affiche les pairs pseudo/adresse pour chaque client
- 4 : Si un message est reçu et que le client destinataire est connu (correspondance dans la table), alors le message lui est envoyé
- 9 : Si un message est reçu, et que celui qui a envoyé est connu (correspondance dans la table), alors le message est affiché. Si celui qui envoie n'est pas connu, alors on affiche, mais en précisant que c'est une personne non connue.

Le fichier clibeuip.c initialise lui le client, qui se connectera au serveur broadcast, afin de pouvoir lui envoyer différentes commandes (ci-dessus).

Ce n'est pas un code qui boucle, donc il faut relancer l'executable avec les différents paramètres à chaque fois qu'on veut envoyer un message, ou une commande. Voici ce qu'il faut spécifier lors de l'appel de l'executable :

- L'ip du serveur
- Pseudo de la cible
- Message

L'exectuable se connecte au serveur, et envoie simplement le message sur le socket au serveur, qui se charge de faire la communication avec les autres serveurs.