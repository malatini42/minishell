# 🔧 Comprendre les corrections de Minishell

Les extraits « avant » viennent de la [version évaluée ici](https://github.com/malatini42/minishell/tree/dd28b011dad6e2a74ae9605d0f93a4193ae9dda6). Certains passages sont abrégés pour isoler le mécanisme.

## 1. Pourquoi un long heredoc pouvait bloquer

Avec `cat <<FIN`, le shell lit les lignes jusqu’au délimiteur, puis les fournit à `cat`. Un tube a une capacité limitée. Si le fils remplit le tube pendant que le parent attend sa fin, chacun attend une action de l’autre.

**Avant** · Le fils écrivait dans le tube et le parent attendait avant de donner la lecture à la commande.

```c
write(heredoc_pipe[1], line, ft_strlen(line));
/* Dans le parent */
waitpid(pid, &ret, 0);
f->fd = heredoc_pipe[0];
```

**Après** · [heredoc.c](minishell/srcs/execution/redirections/heredoc.c) ouvre un fichier temporaire privé et retire immédiatement son nom. Après la collecte, le parent rembobine le fichier.

```c
f->fd = mkstemp(path);
if (f->fd < 0 || unlink(path) < 0)
    return (1);
/* Collecte et attente du fils */
if (lseek(f->fd, 0, SEEK_SET) < 0)
    return (1);
```

Le noyau libère le fichier à la fermeture du dernier descripteur. La place disponible sur disque reste une limite. Le test utilise une ligne de 140 000 caractères et vérifie tout le contenu. Un délimiteur entre guillemets conserve le texte `$USER` au lieu de le développer.

## 2. Combien de valeurs faut-il garder pour `$?` ?

**Avant** · Chaque résultat ajoutait un maillon. L’ajout parcourait la liste et la lecture refaisait le trajet.

```c
tmp = mem->ret_list->first;
while (tmp->next)
    tmp = tmp->next;
tmp->next = elem;
```

**Après** · Un entier suffit, même après des milliers de commandes.

```c
mem->status = status;
/* Pendant le développement de $? */
ito = ft_itoa(m->status, m);
```

Essayez `false | true` puis `echo $?`. Vous obtenez 0 car le dernier processus a réussi. Inversez les deux commandes pour obtenir 1.

## 3. Qui possède le tube ?

```mermaid
flowchart LR
  A["cat large"] -->|tube| B["head -n 1"]
  B --> C["terminal"]
  P["shell parent"] -. "attend les deux fils" .-> A
  P -. "retient le statut final" .-> B
```

Le parent ferme chaque sortie dès qu’il a lancé son producteur. Il garde l’entrée suivante juste assez longtemps pour la transmettre. Quand `head` a lu sa ligne, le producteur peut ainsi recevoir SIGPIPE. Le testeur limite chaque exécution de script à 32 descripteurs et lance notamment une chaîne de 33 commandes.

Une commande interne seule comme `cd` peut modifier le parent. Dans `cd folder | cat`, le changement de répertoire reste dans un fils. Les redirections suivent l’ordre écrit. Ainsi `cat >out <missing` crée le fichier avant de constater l’erreur, alors que `cat <missing >out` échoue avant sa création.

## 4. Tester le clavier et les erreurs

Le [testeur](minishell/tests/test_shell.py) compare le code de sortie, les octets écrits en sortie standard, la présence d’un diagnostic et les fichiers produits. Le texte exact des diagnostics dépend du système. Treize contrôles spécifiques couvrent les arguments invalides de `exit`, la reprise après une faute de syntaxe et `SHLVL`.

| Geste dans un pseudo-terminal | Résultat attendu |
| --- | --- |
| Ctrl-C pendant la saisie | Ligne abandonnée, statut 130 |
| Ctrl-C pendant une commande | SIGINT, soit 128 + 2 |
| Ctrl-\\ pendant une commande | SIGQUIT, soit 128 + 3 |
| Ctrl-D sur une ligne vide | Fin du shell |

Le fils annonce qu’il est prêt avant l’envoi du signal. Le test vide aussi la sortie du terminal jusqu’à la fin du processus. Cela évite de confondre un délai de démarrage ou de fermeture avec une erreur du shell.

## 5. Relire le projet avec la grille de 42

La [grille conservée](minishell/Minishell_grille_correction.pdf) guide les essais. Pour une nouvelle évaluation, vérifier dans le sujet de la promotion les fonctions autorisées, notamment `mkstemp`, `lseek` et le mécanisme `rl_event_hook` de GNU Readline. Norminette signale la déclaration et la définition du même indicateur global `volatile sig_atomic_t`. Le gestionnaire de SIGINT signale l’interruption et écrit un saut de ligne. Readline rafraîchit l’affichage en dehors du gestionnaire.

## 6. Comparer deux versions de Bash

Essaie cette séquence dans Minishell.

```sh
exit 1 2
echo $?
echo survivor
```

La commande reçoit trop d’arguments. Le shell signale l’erreur et continue
à lire la ligne suivante. Bash 3.2.57 sur macOS affiche `1`, tandis que
Bash 5.3.3 sur Alpine Linux affiche `2`. Minishell conserve le statut `1`
sur les deux plateformes, comme dans la version du projet avant cette correction.

Auparavant, le test déduisait la valeur attendue de la version de Bash
installée. Une même compilation pouvait donc réussir sur Mac et échouer
sur une machine Linux plus récente.

```python
# Avant, le statut de référence changeait selon le poste.
"exit 1 2\necho $?"

# Après, on compare la poursuite de l’exécution avec Bash.
"exit 1 2\necho survivor"

# On vérifie séparément le choix du projet pour quatre listes d’arguments.
script = "exit " + args + "\necho $?\necho survivor"
assert run([SHELL], script, root) == (0, b"1\nsurvivor\n", True, {})
```

Dans le dernier test, `0` est le statut du dernier `echo`. La sortie
`1` est le statut de la commande `exit` refusée. Le booléen confirme
qu’un diagnostic a été écrit sur la sortie d’erreur.
