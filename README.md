# 🐚 Minishell · 42

**Projet du tronc commun validé à 101 % le 30 septembre 2021.**
[Grille de correction](minishell/Minishell_grille_correction.pdf) · [Vidéo historique](https://youtu.be/950xRbIqjUo) · [Comprendre les correctifs](correctif.md)

Que se passe-t-il entre la touche Entrée et le résultat d’une commande ? À 42, nous avons écrit un interpréteur en C pour suivre ce trajet, du premier guillemet au dernier processus.

![Session dans le Minishell historique](minishell.gif)

## 🚀 Lancer le shell

Depuis la racine du dépôt, installer GNU Readline et les outils de compilation. Pour les tests, prévoir aussi Python 3.8 ou plus et Bash.

| Environnement | Installation |
| --- | --- |
| macOS avec les outils de développement Apple et Homebrew | `brew install readline python` |
| Debian ou Ubuntu | `sudo apt install build-essential libreadline-dev python3 bash` |
| Windows | [Installer Ubuntu dans WSL 2](WINDOWS.md) |

```sh
make -C minishell
./minishell/minishell
```

## 🔬 Une expérience à essayer

```sh
export PRENOM=Mahaut
echo "Bonjour $PRENOM" | tr a-z A-Z > message.txt
cat < message.txt
echo '$PRENOM'
exit
```

La première commande ajoute une variable au shell. Les guillemets doubles permettent de lire sa valeur. Le tube transmet la phrase à `tr`, puis la redirection écrit le résultat dans le fichier. Les guillemets simples de la dernière commande `echo` conservent le texte littéral `$PRENOM`.

## 🧪 Vérifier une modification

```sh
make -C minishell test
make -C minishell fclean
```

Le [testeur Python](minishell/tests/test_shell.py) lance les exécutables dans un dossier temporaire et compare leur comportement. La suite comprend 116 comparaisons avec Bash et 13 contrôles propres au projet, dont le [statut de `exit` selon la version de Bash](correctif.md#6-comparer-deux-versions-de-bash). Un pseudo-terminal permet aussi de vérifier les touches de contrôle. Les workflows GitHub Actions sont à déclenchement manuel.

Le périmètre couvre les commandes simples, les variables, les redirections, les tubes et sept commandes internes. Les opérateurs conditionnels, les groupes entre parenthèses et les jokers de la partie bonus restent hors de cette version.
