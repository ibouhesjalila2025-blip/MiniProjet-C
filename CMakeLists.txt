cmake_minimum_required(VERSION 3.10)
project(snoopy C)

set(CMAKE_C_STANDARD 99)

add_executable(snoopy
        main.c menu.c jeu.c niveau.c snoopy.c balle.c blocs.c
        affichage.c temps.c pause.c score.c sauvegarde.c motdepasse.c)
