# 🐚 minishell — comprendre ce qui se passe derrière un shell

> Construire une petite interface de commande en C, du texte saisi jusqu’à l’exécution des processus.

![Démonstration de minishell](./minishell.gif)

## 🎯 Le défi

Minishell est un shell pédagogique inspiré de Bash. Il lit les commandes, les découpe, interprète une partie de la syntaxe, puis exécute les commandes intégrées ou les programmes disponibles dans l’environnement.

L’implémentation couvre les built-ins usuels (`echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`), les pipes, les redirections et les here-documents. Ce n’est pas un remplacement complet de Bash : l’objectif est de comprendre les mécanismes essentiels.

## 🧠 Notions travaillées

- analyse lexicale et parsing d’une mini-syntaxe;
- environnement et expansion des variables;
- `fork`, `execve`, `wait`, pipes et descripteurs;
- redirections, here-documents et signaux;
- gestion des erreurs, codes de retour et libération de structures.

## 🛠️ Compiler et essayer

```sh
cd minishell
make
./minishell
```

La compilation utilise GNU Readline. Selon le système, il peut être nécessaire d’installer cette dépendance et d’adapter ses chemins d’inclusion.

La fiche de correction archivée est disponible dans [`minishell/Minishell_grille_correction.pdf`](./minishell/Minishell_grille_correction.pdf).

## 📅 Repère historique

Projet du Common Core. Le README d’origine mêlait la mention **« 2022 »** et un résultat **101 % daté du 30 septembre 2021**; la période exacte est donc à confirmer. Le score est historique et lié au barème de validation de l’époque.
