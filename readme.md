# Cosmological & Galactic Simulation (2D N-Body)

Simulation 2D à N-corps développée en **C** avec **Raylib**, proposant un menu interactif pour lancer une simulation N-corps générique ou une simulation de galaxie spirale avec placement initial en bras logarithmiques et dispersion de vitesses.

> *Note : ce fichier constitue une base de documentation évolutive. Les paramètres physiques, les unités et l'architecture des modules sont amenés à évoluer au fil des itérations.*

---

## Fonctionnalités actuelles

* **Menu principal interactif (Raylib)** : sélection entre le mode *N-Body*, le mode *Galaxy* ou la fermeture de l'application.
* **Initialisation galactique en spirale logarithmique** :
        * Répartition des étoiles sur $K$ bras spiraux avec rayon minimal/maximal et jitter angulaire.
        * Attribution aléatoire des masses d'étoiles dans une plage définie.
        * Calcul de la vitesse orbitale initiale avec prise en compte de la dynamique galactique et ajout d'une dispersion de vitesses (loi normale centrée réduite $Z \sim \mathcal{N}(0, 1)$ pondérée par un écart-type $\sigma$).
* **Moteur physique N-corps** :
        * Calcul des interactions gravitationnelles avec terme d'adoucissement (*softening* $\epsilon$) pour éviter les singularités lors des passages rapprochés.
        * Mise à jour des vitesses et positions par intégration temporelle (schéma semi-implicite d'Euler en cours d'évolution / d'affinage).

---

## Modèle physique et hypothèses

* **Gravitation adoucie ($\epsilon$)** : permet de limiter les accélérations divergentes lors des rencontres proches entre étoiles ou près du centre.
* **Vitesses initiales et dispersion** : combinaison d'une composante orbitale de référence et de variations aléatoires gaussiennes (écarts radiaux et tangentiels contrôlés par $\sigma$) afin de limiter un entassement trop rigide des bras spiraux.
* **Points d'attention en cours d'équilibrage** :
        * Cohérence entre la masse attractive utilisée pour la vitesse initiale et la force nette ressentie (centre + contribution des étoiles / profil étendu).
        * Alignement des ordres de grandeur ($G$, masses, distances en pixels, pas de temps `dt`) et stabilité à long terme des orbites.

---

## Architecture du projet

*L'organisation ci-dessous reflète le compartimentage du projet (à adapter selon les noms exacts de tes dossiers/fichiers) :*

* `menu` / rendu : gestion de la fenêtre Raylib, boutons interactifs et affichage.
* `initialisation` (`galaxySetPositionMassVelocity`, spirale logarithmique, tirages aléatoires / loi normale) : placement des étoiles, masses et vitesses initiales.
* `physique` (`galaxyGravitationalInteraction`, `galaxyUpdatePosition`, constantes et pas de temps) : forces gravitationnelles et intégration temporelle.
* `headers` (`render_include.h`, `physics_include.h`, structures `t_object`, `t_centerOfGalaxy`, `t_polar`, `t_button`) : définitions de types et interfaces entre modules.

---

## Prérequis et compilation

### Prérequis
* Compilateur C compatible C99/C11 (ex. `gcc` ou `clang`)
* Bibliothèque **Raylib** installée et liée (`-lraylib`)
* Bibliothèque mathématique standard (`-lm` sous Linux/macOS si nécessaire)

### Compilation (exemple)
Adapte les chemins selon ta structure de dossiers :

```bash
gcc -Wall -Wextra -std=c11 src/*.c -Iinclude -lraylib -lm -o simulation