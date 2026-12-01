//
// Created by Clément on 29/11/2026.
//
#include "../include_physics/physics_include.h"

double normalFunction(double const μ, double const  σ, double const x) {
    return Φ((x-μ)/σ);
}
 //ajouter methode box muller