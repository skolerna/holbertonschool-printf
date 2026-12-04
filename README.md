<a id="english"></a>

# 🇬🇧 Our `_printf()` function

> [!NOTE]
> 🇫🇷 **La version française de ce README se trouve plus bas.** [Aller à la version française](#francais)

&nbsp;

This project consists in recreating a simplified version of the C standard library `printf()` function. Our function, called `_printf()`, prints text and variadic arguments using format specifiers. It relies mainly on `write()`, on variadic functions (`va_list`, `va_start`, `va_arg`, `va_end`) and on function pointers.

The project is carried out in pairs as part of our training at Holberton School.

## Description

The goal is to understand how `printf()` works by developing our own output function. Our `_printf()` must:  

- go through a character string;  
- print ordinary characters;  
- identify the specifiers following `%`;  
- call the function matching the specifier;  
- count and return the number of printed characters;  
- return `-1` on error.

We use `_putchar()`, which relies on `write()`, to print characters.

## Prototype

```c
int _printf(const char *format, ...);
```

- `format`: string to print, which may contain specifiers.  
- `...`: additional arguments, in variable number.  
- Return value: number of printed characters (not counting the final null byte), `0` for an empty format, or `-1` on error.

The prototypes of our functions are declared in `main.h`.

## Supported specifiers

| Specifier | Output | Example |
| :---- | :---- | :---- |
| `%c` | a character | `_printf("%c", 'A');` |
| `%s` | a string (`(null)` if the pointer is `NULL`) | `_printf("%s", "Hello");` |
| `%%` | the `%` character | `_printf("100%%");` |
| `%d` | a signed decimal integer | `_printf("%d", 42);` |
| `%i` | a signed decimal integer | `_printf("%i", -42);` |

Flags, field width, precision, length modifiers and buffering are not supported.

## File structure

```
holbertonschool-printf/
├── main.h
├── printf.c
├── switch.c
├── print_spec.c
├── _putchar.c
├── test/
│   ├── main.c
│   └── 0_compte_rendu.txt
└── README.md
```

&nbsp;

| File | Content |
| :---- | :---- |
| `main.h` | prototypes and the `form_t` structure |
| `printf.c` | `_printf()` and `call_spec()` |
| `switch.c` | `get_form_funct()`, which selects the function matching the specifier |
| `print_spec.c` | `form_char()`, `form_string()`, `form_percent()`, `form_int()` and its helper `recurciv_int()` |
| `_putchar.c` | `_putchar()`, which prints a character with `write()` |
| `test/` | test files and project report |
| `README.md` | project documentation |

## How it works

### `_printf()`

`_printf()` goes through the `format` string character by character. An ordinary character is printed directly with `_putchar()`. When it meets a `%`, it calls `call_spec()` to handle the following specifier. The `count` variable keeps track of the printed characters and is returned at the end of the function.

### `call_spec()`

We added `call_spec()` to separate responsibilities and shorten `_printf()`, in order to comply with the Betty style.

```c
int call_spec(char specifier, va_list *args);
```

This function:

1. gets the specifier;  
2. turns it into a string ending with `'\0'`;  
3. calls `get_form_funct()` to find the matching function;  
4. if the pointer is `NULL` (unknown specifier), prints the `%` and the specifier as they are and returns `2`;  
5. otherwise calls the selected function;  
6. returns the number of printed characters, or `-1` on error.

### `get_form_funct()`

This function, located in `switch.c`, uses an array of `form_t` structures that maps each specifier to a function pointer:

```c
form_t ops[] = {
	{"c", form_char},
	{"s", form_string},
	{"%", form_percent},
	{"d", form_int},
	{"i", form_int},
	{NULL, NULL}
};
```

The last structure, made of two `NULL`, marks the end of the array. After checking that the received pointer is not `NULL`, the function goes through the array with a `for` loop and compares characters directly:

```c
if (s[0] == ops[i].format_conversion[0] && s[1] == '\0')
```

This character-by-character comparison avoids `strcmp()`, which is not among the allowed functions. If a match is found, `get_form_funct()` returns the pointer to the associated function, otherwise `NULL`. This design makes it possible to add a specifier without modifying `_printf()`: write its print function, declare its prototype in `main.h` and add a line to the array.

### Print functions

They are located in `print_spec.c`.

- `form_char()` gets a character with `va_arg()` and prints it with `_putchar()`.  
- `form_string()` gets a string with `va_arg()` and prints its characters one by one. If the received pointer is `NULL`, it prints `(null)`.  
- `form_percent()` prints the `%` character without consuming a variadic argument.  
- `form_int()` gets an `int` with `va_arg()` and stores it in a `long`, so that `INT_MIN` can be negated safely. It prints a `-` sign for a negative number, then the digits.  
- `recurciv_int()` is the helper of `form_int()`: it prints the digits recursively, from the most significant to the least significant, and returns the number of digits printed.  

Each one returns the number of printed characters, or `-1` on error.

### Variadic arguments

| Element | Role |
| :---- | :---- |
| `va_list` | declare the argument list |
| `va_start()` | initialize this list |
| `va_arg()` | get the next argument |
| `va_end()` | end the use of the list |

We pass a `va_list *` pointer to the print functions so that they go through the same argument list one after the other. Arguments are thus retrieved in the right order, even when several different specifiers appear in the same string.

### Output

`_putchar()` is the only function that calls `write()`. It is used by `_printf()` as well as by the print functions, which centralizes writing and lets a write error propagate up to `_printf()`.

### Error handling

`_printf()` returns `-1` in particular when:

- `format` is `NULL`;  
- a `%` stands alone at the end of the string;  
- a write with `_putchar()` fails.

An unknown specifier is not an error: `call_spec()` prints the `%` and the following character as they are, and `_printf()` counts 2 printed characters.

## Compilation

From the root of the repository:

```sh
gcc -Wall -Wextra -Werror -pedantic -std=gnu89 -Wno-format -I. *.c test/main.c -o test_printf
./test_printf
```

The test file must contain a `main()` function. In practice, Holberton provides its own `main.c` when `_printf()` is checked.

The `-Wno-format` option avoids some gcc warnings when `_printf()` is compared with the real `printf()` in our tests.

## Usage

Here are examples of `_printf()` calls, as they would appear in the `main.c` provided:

```c
#include "main.h"

_printf("Bonjour %s !\n", "Holberton");    /* Bonjour Holberton ! */
_printf("Initiale : %c\n", 'A');            /* Initiale : A */
_printf("Progression : 100%%\n");           /* Progression : 100% */
_printf("%s %c %s\n", "Alice", 'B', "Bob"); /* Alice B Bob */
_printf("Nombre : %d\n", 42);              /* Nombre : 42 */
_printf("Négatif : %i\n", -762534);        /* Négatif : -762534 */
```

&nbsp;

## Requirements and constraints

- `gcc` compiler with the options `-Wall -Werror -Wextra -pedantic -std=gnu89`  
- Betty style (`betty-style.pl` and `betty-doc.pl`)  
- No global variables  
- At most five functions per file  
- All prototypes in `main.h`, protected by an include guard  
- A newline at the end of each file (Betty)  
- Output exclusively through `_putchar` (function provided by Holberton)  
- Allowed functions and macros: `write`, `malloc`, `free`, `va_start`, `va_end`, `va_copy`, `va_arg`  
- No file containing `main` at the root of the repository

## Concrete example

```c
#include <stdio.h>
#include "main.h"

int main(void)
{
	int count;

	count = _printf("Hello %s! Grade: %c (100%%)\n", "Alex", 'A');
	printf("Return value: %d\n", count);
	return (0);
}
```

Output:

```
Hello Alex! Grade: A (100%)
Return value: 28
```

The first line is printed by `_printf()`. The standard `printf()` is only used here to display the returned value, i.e. 28 characters, newline included.

## Tests

We tested `_printf()` on several cases: characters, strings and integers (positive, negative, zero, `INT_MAX`, `INT_MIN`), several successive specifiers, several `%%`, empty string, null character `'\0'`, `NULL` pointer for `%s`, `NULL` format, `%` without a specifier, unknown specifier and number of returned characters. Several outputs and return values were compared with those of `printf()`. All these tests are validated.

### Edge cases

| Call | Output | Return value |
| :---- | :---- | :---- |
| `_printf("")` | none | `0` |
| `_printf(NULL)` | none | `-1` |
| `_printf("abc%")` | `abc` | `-1` |
| `_printf("%s", NULL)` | `(null)` | `6` |
| `_printf("%%%%")` | `%%` | `2` |
| `_printf("%c", '\0')` | invisible character | `1` |
| `_printf("%d", 0)` | `0` | `1` |
| `_printf("%i", -42)` | `-42` | `3` |
| `_printf("%d", INT_MIN)` | `-2147483648` | `11` |
| `_printf("%z")` | `%z` | `2` |

On an unknown specifier, `_printf()` prints the `%` and the following character as they are and returns 2. A `%` alone at the end of the format returns `-1`.

### Betty

The code style was checked with `betty *.c main.h`.  
`_printf()` was split with `call_spec()` to comply with the 40-line limit.

### Valgrind

```sh
valgrind --leak-check=full --show-leak-kinds=all ./test_printf
```

During our tests, Valgrind reported no leaks and no memory errors (`ERROR SUMMARY: 0 errors from 0 contexts`). This version of `_printf()` does not use dynamic memory allocation.

## Teamwork

Before coding, we defined the architecture of the program and the role of each function together, then drew a flowchart to visualize the overall behavior of `_printf()`, its conditions and the links between functions. We then worked both together and separately on the different files, depending on how the project progressed.

Our organization relies on Git and GitHub:

- one branch per person;  
- commits to record changes;  
- Pull Requests reviewed by the other person before merging into `main`;  
- tests after each change.

## Authors

- Amandine ([@skolerna](https://github.com/skolerna))  
- Simon ([@Simondbf](https://github.com/Simondbf))

> [!TIP]
> 🇫🇷 **La version française commence juste en dessous.** [Retour en haut (English)](#english)

---

<a id="francais"></a>

# 🇫🇷 Notre fonction \_printf()

> [!NOTE]
> 🇬🇧 **The English version of this README is above.** [Back to the English version](#english)

&nbsp;

Ce projet consiste à recréer une version simplifiée de la fonction `printf()` de la bibliothèque standard C. Notre fonction, appelée `_printf()`, affiche du texte et des arguments variadiques à l'aide de spécificateurs de format. Elle repose principalement sur `write()`, sur les fonctions variadiques (`va_list`, `va_start`, `va_arg`, `va_end`) et sur des pointeurs de fonction.

Le projet est réalisé en binôme dans le cadre de notre formation à Holberton School.

## Description

L'objectif est de comprendre le fonctionnement de `printf()` en développant notre propre fonction d'affichage. Notre `_printf()` doit :

- parcourir une chaîne de caractères ;  
- afficher les caractères ordinaires ;  
- identifier les spécificateurs après `%` ;  
- appeler la fonction correspondant au spécificateur ;  
- compter et retourner le nombre de caractères affichés ;  
- retourner `-1` en cas d'erreur.

Nous utilisons `_putchar()`, qui repose sur `write()`, pour afficher les caractères.

## Prototype

```c
int _printf(const char *format, ...);
```

- `format` : chaîne à afficher, pouvant contenir des spécificateurs.  
- `...` : arguments supplémentaires, en nombre variable.  
- Valeur de retour : nombre de caractères affichés (sans compter l'octet nul final), `0` pour un format vide, ou `-1` en cas d'erreur.

Les prototypes de nos fonctions sont déclarés dans `main.h`.

## Spécificateurs pris en charge

| Spécificateur | Sortie | Exemple |
| :---- | :---- | :---- |
| `%c` | un caractère | `_printf("%c", 'A');` |
| `%s` | une chaîne (`(null)` si le pointeur est `NULL`) | `_printf("%s", "Hello");` |
| `%%` | le caractère `%` | `_printf("100%%");` |
| `%d` | un entier signé en base 10 | `_printf("%d", 42);` |
| `%i` | un entier signé en base 10 | `_printf("%i", -42);` |

Les drapeaux, la largeur, la précision, les modificateurs de longueur et la mise en tampon ne sont pas pris en charge.

## Organisation des fichiers

```
holbertonschool-printf/
├── main.h
├── printf.c
├── switch.c
├── print_spec.c
├── _putchar.c
├── test/
│   ├── main.c
│   └── 0_compte_rendu.txt
└── README.md
```

&nbsp;

| Fichier | Contenu |
| :---- | :---- |
| `main.h` | prototypes et structure `form_t` |
| `printf.c` | `_printf()` et `call_spec()` |
| `switch.c` | `get_form_funct()`, qui sélectionne la fonction correspondant au spécificateur |
| `print_spec.c` | `form_char()`, `form_string()`, `form_percent()`, `form_int()` et sa fonction auxiliaire `recurciv_int()` |
| `_putchar.c` | `_putchar()`, qui affiche un caractère avec `write()` |
| `test/` | fichiers de test et compte rendu du projet |
| `README.md` | documentation du projet |

## Fonctionnement

### `_printf()`

`_printf()` parcourt la chaîne `format` caractère par caractère. Un caractère ordinaire est affiché directement avec `_putchar()`. Lorsqu'elle rencontre un `%`, elle appelle `call_spec()` pour traiter le spécificateur suivant. La variable `count` comptabilise les caractères affichés et est retournée à la fin de la fonction.

### `call_spec()`

Nous avons ajouté `call_spec()` pour séparer les responsabilités et réduire la longueur de `_printf()`, afin de respecter les normes Betty.

```c
int call_spec(char specifier, va_list *args);
```

Cette fonction :

1. récupère le spécificateur ;  
2. le transforme en chaîne terminée par `'\0'` ;  
3. appelle `get_form_funct()` pour trouver la fonction correspondante ;  
4. si le pointeur est `NULL` (spécificateur inconnu), affiche le `%` et le spécificateur tels quels et retourne `2` ;  
5. sinon appelle la fonction sélectionnée ;  
6. retourne le nombre de caractères affichés, ou `-1` en cas d'erreur.

### `get_form_funct()`

Cette fonction, située dans `switch.c`, utilise un tableau de structures `form_t` qui associe chaque spécificateur à un pointeur de fonction :

```c
form_t ops[] = {
	{"c", form_char},
	{"s", form_string},
	{"%", form_percent},
	{"d", form_int},
	{"i", form_int},
	{NULL, NULL}
};
```

La dernière structure, composée de deux `NULL`, marque la fin du tableau. Après avoir vérifié que le pointeur reçu n'est pas `NULL`, la fonction parcourt le tableau avec une boucle `for` et compare les caractères directement :

```c
if (s[0] == ops[i].format_conversion[0] && s[1] == '\0')
```

Cette comparaison caractère par caractère évite le recours à `strcmp()`, qui ne figure pas parmi les fonctions autorisées. Si une correspondance est trouvée, `get_form_funct()` retourne le pointeur vers la fonction associée, sinon `NULL`. Cette organisation permet d'ajouter un spécificateur sans modifier `_printf()` : il suffit d'écrire sa fonction d'affichage, de déclarer son prototype dans `main.h` et d'ajouter une ligne au tableau.

### Fonctions d'affichage

Elles se trouvent dans `print_spec.c`.

- `form_char()` récupère un caractère avec `va_arg()` et l'affiche avec `_putchar()`.  
- `form_string()` récupère une chaîne avec `va_arg()` et affiche ses caractères un par un. Si le pointeur reçu est `NULL`, elle affiche `(null)`.  
- `form_percent()` affiche le caractère `%` sans consommer d'argument variadique.
- `form_int()` récupère un `int` avec `va_arg()` et le range dans un `long`, ce qui permet de passer `INT_MIN` en positif sans dépassement. Elle affiche un signe `-` si le nombre est négatif, puis les chiffres.  
- `recurciv_int()` est la fonction auxiliaire de `form_int()` : elle affiche les chiffres de façon récursive, du plus significatif au moins significatif, et retourne le nombre de chiffres affichés.  

Chacune retourne le nombre de caractères affichés, ou `-1` en cas d'erreur.

### Arguments variadiques

| Élément | Rôle |
| :---- | :---- |
| `va_list` | déclarer la liste des arguments |
| `va_start()` | initialiser cette liste |
| `va_arg()` | récupérer l'argument suivant |
| `va_end()` | terminer l'utilisation de la liste |

Nous transmettons un pointeur `va_list *` aux fonctions d'affichage afin qu'elles parcourent successivement la même liste d'arguments. Les arguments sont ainsi récupérés dans le bon ordre, même lorsque plusieurs spécificateurs différents figurent dans une même chaîne.

### Affichage

`_putchar()` est la seule fonction à appeler `write()`. Elle est utilisée aussi bien par `_printf()` que par les fonctions d'affichage, ce qui centralise l'écriture et permet de propager une erreur d'écriture jusqu'à `_printf()`.

### Gestion des erreurs

`_printf()` retourne `-1` notamment lorsque :

- `format` vaut `NULL` ;  
- un `%` se trouve seul à la fin de la chaîne ;  
- une écriture avec `_putchar()` échoue.

Un spécificateur inconnu n'est pas une erreur : `call_spec()` affiche le `%` et le caractère suivant tels quels, et `_printf()` compte 2 caractères affichés.

## Compilation

Depuis la racine du dépôt :

```sh
gcc -Wall -Wextra -Werror -pedantic -std=gnu89 -Wno-format -I. *.c test/main.c -o test_printf
./test_printf
```

Le fichier de test doit contenir une fonction `main()`. En pratique, Holberton fournit son propre `main.c` lors de la vérification de `_printf()`.

L'option `-Wno-format` évite certains avertissements de gcc lorsque `_printf()` est comparée au véritable `printf()` dans nos tests.

## Utilisation

Voici des exemples d'appels à `_printf()`, tels qu'ils figureraient dans le `main.c` fourni :

```c
#include "main.h"

_printf("Bonjour %s !\n", "Holberton");    /* Bonjour Holberton ! */
_printf("Initiale : %c\n", 'A');            /* Initiale : A */
_printf("Progression : 100%%\n");           /* Progression : 100% */
_printf("%s %c %s\n", "Alice", 'B', "Bob"); /* Alice B Bob */
_printf("Nombre : %d\n", 42);              /* Nombre : 42 */
_printf("Négatif : %i\n", -762534);        /* Négatif : -762534 */
```

&nbsp;

## Prérequis et contraintes

- Compilateur `gcc` avec les options `-Wall -Werror -Wextra -pedantic -std=gnu89`  
- Norme Betty (`betty-style.pl` et `betty-doc.pl`)  
- Aucune variable globale  
- Cinq fonctions au maximum par fichier  
- Tous les prototypes dans `main.h`, protégé par une garde d'inclusion  
- Un retour à la ligne à la fin de chaque fichier (Betty)  
- Affichage exclusivement via `_putchar` (fonction fournie par Holberton)  
- Fonctions et macros autorisées : `write`, `malloc`, `free`, `va_start`, `va_end`, `va_copy`, `va_arg`  
- Aucun fichier contenant `main` à la racine du dépôt

## Exemple concret

```c
#include <stdio.h>
#include "main.h"

int main(void)
{
	int count;

	count = _printf("Hello %s! Grade: %c (100%%)\n", "Alex", 'A');
	printf("Return value: %d\n", count);
	return (0);
}
```

Sortie :

```
Hello Alex! Grade: A (100%)
Return value: 28
```

La première ligne est produite par `_printf()`. Le `printf()` standard n'est utilisé ici que pour afficher la valeur retournée, soit 28 caractères, retour à la ligne compris.

## Tests

Nous avons testé `_printf()` sur plusieurs cas : caractères, chaînes et entiers (positif, négatif, zéro, `INT_MAX`, `INT_MIN`), plusieurs spécificateurs successifs, plusieurs `%%`, chaîne vide, caractère nul `'\0'`, pointeur `NULL` pour `%s`, format `NULL`, `%` sans spécificateur, spécificateur inconnu et nombre de caractères retournés. Plusieurs affichages et valeurs de retour ont été comparés à ceux de `printf()`. Tous ces tests sont validés.

### Cas particuliers

| Appel | Affichage | Valeur retournée |
| :---- | :---- | :---- |
| `_printf("")` | aucun | `0` |
| `_printf(NULL)` | aucun | `-1` |
| `_printf("abc%")` | `abc` | `-1` |
| `_printf("%s", NULL)` | `(null)` | `6` |
| `_printf("%%%%")` | `%%` | `2` |
| `_printf("%c", '\0')` | caractère non visible | `1` |
| `_printf("%d", 0)` | `0` | `1` |
| `_printf("%i", -42)` | `-42` | `3` |
| `_printf("%d", INT_MIN)` | `-2147483648` | `11` |
| `_printf("%z")` | `%z` | `2` |

Devant un spécificateur inconnu, `_printf()` affiche le `%` et le caractère suivant tels quels et retourne 2. Un `%` seul en fin de format retourne `-1`.

### Betty

Le style du code a été vérifié avec `betty *.c main.h`.  
`_printf()` a été scindée avec `call_spec()` pour respecter la limite de 40 lignes.

### Valgrind

```sh
valgrind --leak-check=full --show-leak-kinds=all ./test_printf
```

Lors de nos tests, Valgrind n'a signalé aucune fuite ni erreur mémoire (`ERROR SUMMARY: 0 errors from 0 contexts`). Cette version de `_printf()` n'utilise pas d'allocation dynamique.

## Organisation du travail

Avant de coder, nous avons défini ensemble l'architecture du programme et le rôle de chaque fonction, puis réalisé un flowchart pour visualiser le fonctionnement général de `_printf()`, ses conditions et les liens entre les fonctions. Nous avons travaillé ensemble et séparément sur les différents fichiers selon l’avancée du projet.

Notre organisation repose sur Git et GitHub :

- une branche par personne ;  
- des commits pour enregistrer les changements ;  
- des Pull Requests relues par l'autre avant fusion dans `main` ;  
- des tests après chaque modification.

## Auteurs

- Amandine ([@skolerna](https://github.com/skolerna))  
- Simon ([@Simondbf](https://github.com/Simondbf))
