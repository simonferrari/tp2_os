Architecture pour effectuer du broadcast sur un serveur local.

Le fichier servudp.c initialise le serveur qui va recevoir des messages d'un client. Il suffit de lancer l'executable pour le lancer.

Il va ensuite attendre qu'un client se branche sur le socket, et ensuite attendre de recevoir un message. S'il en reçoit un, il fera l'ACK vers le client

Le fichier cliudp.c initialise lui le client, qui se connectera au serveur.

Ce n'est pas un code qui boucle, donc il faut relancer l'executable avec les différents paramètres à chaque fois qu'on veut envoyer un message, ou une commande. Voici ce qu'il faut spécifier lors de l'appel de l'executable :

- L'ip du serveur
- Le port (ici 9999)
- Message

L'exectuable se connecte au serveur, et envoie simplement le message sur le socket au serveur. Il attend ensuite l'ACK du serveur.