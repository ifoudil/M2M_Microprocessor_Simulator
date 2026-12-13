# M2M_Microprocessor_Simulator

## Présentation du projet : 

Dans le cadre de notre projet de SAE d'INF 150, nous avons réalisé le code assembleur ainsi que la partie simulateur.

L'assembleur permet de lire un fichier contenant des instructions et des directives, puis de traiter les informations afin de générer un fichier binaire.

Notre équipe est composée d'Islem Foudil et d'Elena Poll.

Nous avons fait le choix de commencer notre projet ensemble afin de construire les structures pour la partie instruction. Nous avons également travaillé ensemble sur la partie binaire. Puis, nous nous sommes séparés les tâches afin qu'Islem fasse le simulateur. Elena a continué la partie assembleur avec les directives. 

### Pour la partie assembleur : 
Le programme ouvre un fichier et le lit ligne par ligne, puis chaque ligne est analysée. 
Suite à cela, le programme distingue deux types de lignes : les instructions et les directives.
Les directives déclarées à la fin des fichiers assembleurs ont posé quelques problèmes, notamment au niveau du code, ce qui a engendré plusieurs modifications. Nous avons d'abord codé la partie instructions, puis effectué la partie directive. Nous avons commencé par les directives déclarées avant les instructions, puis en apportant diverses solutions. Nous avons fait le choix d'enregistrer dans la table des symboles les différentes valeurs si celles-ci étaient déclarées, ou de déclarer le label puis la valeur associée. Pour cela, nous avons modifié la structure pour permettre de renseigner si la valeur était assignée ou pas. Les directives CON ont été assez faciles à coder car correspondaient directement à la valeur, contrairement à VAR et DAT qui correspondent à des cases mémoires.

Le programme parcourt ensuite les instructions et pour chaque opérande, il vérifie s'il s'agit d'une valeur ou d'un symbole. Si c'est un symbole, on utilise la table des symboles.

Une fois tout cela réalisé, le programme va convertir les instructions en binaire (16 bits) avec trois parties : mnemonique (5 bits), adressage (2 bits) et opérande (9 bits).

Pour finir, les instructions binaire sont écrites dans un fichier binaire.

### Pour la partie simulateur : 
Le programme ouvre des fichiers binaires et effectue le décodage et l'exécution de ceux-ci. À partir de chaque mot binaire de 16 bits lu en mémoire, le simulateur isole d'abord les trois champs de l'instruction (la valeur/opérande sur 9 bits, le mode d'adressage sur 2 bits et le code opération/mnémonique sur 5 bits) grâce à des masques et décalages binaires, puis exécute l'opération correspondante sur les registres (ACC, RX, PC) et la mémoire.
La compréhension du simulateur et des étapes à réalisé a été pas mal compliquée, et donc l'implémentation a mis un peu de temps à débuter, le temps de bien structurer le cycle d'exécution du simulateur et la gestion des registres.

Une fois cela réalisé, nous traduisons chaque partie du binaire pour l'assembleur. Par exemple, pour 0 = LDA pour la partie mnémonique.

A la fin, nous retrouvons une instruction assembleur.

### Bilan : 

Nous avons rencontré quelques difficultés, notamment sur la compréhension du sujet et savoir comment démarrer. Grâce à nos questions et surtout aux réponses de notre professeur, nous avons pu commencer le projet et avancer dessus. Notre professeur nous a permis de nous orienter et de nous donner des axes de travail. Cela nous a permis de structurer notre projet. C'est aussi pour cela que nous avons fait le choix de commencer ce projet à deux en codant ensemble pour organiser notre code et commencer les différentes structures. Nous avons réalisé toute la partie instructions ensemble. Puis nous nous sommes séparées pour pouvoir finir le projet. Nous avons également trouvé que le délai de réalisation était relativement court par rapport à toutes les parties à faire. 

Ce projet nous a permis de mieux comprendre la structure du C et d'être un peu plus à l'aise avec. Nous avons également apprécié le fait de réaliser un projet concret appliqué à notre cours. Ce projet a été bénéfique pour se plonger concrètement dans le fonctionnement de l'assembleur et du simulateur. 

De plus, le TP de simulation assembleur nous a permis de mieux comprendre le fonctionnement physique et nous a permis de visualiser le cheminement.

## Compilation et exécution

### Assembleur

Compiler l'assembleur :
```bash
gcc -Wall -Wextra -Iinclude assembleur/assembleur.c -o ass
```

Assembler un fichier `.m2m` vers un fichier binaire `.bin` :
```bash
./ass test_ass/addition.m2m create_bin_result/addition.bin
```

Assembler tous les fichiers du dossier `test_ass/` en une seule commande :
```bash
for f in test_ass/*.m2m; do echo "=== $f ==="; ./ass "$f" "create_bin_result/$(basename "$f" .m2m).bin"; done
```

---

### Simulateur

Compiler le simulateur :
```bash
gcc -Wall -Wextra -Iinclude simulateur/simulateur.c -o sim
```

Exécuter un fichier binaire `.bin` :
```bash
./sim test_bin/addition.bin
```

Exécuter tous les fichiers binaires du dossier `test_bin/` en une seule commande :
```bash
for f in test_bin/*.bin; do echo "=== $f ==="; ./sim "$f"; done