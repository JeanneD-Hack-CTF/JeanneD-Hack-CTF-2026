#!/bin/bash

# Récupérer la liste des espèces (Pokémon de base)
species=$(curl -s "https://pokeapi.co/api/v2/pokemon-species?limit=10000" | jq -r '.results[].url')

# Déclarer les tableaux PHP
echo "<?php"
echo "\$pokemonEn = ["
for url in $species; do
    name=$(curl -s "$url" | jq -r '.name')
    # Capitalize first letter
    name=$(echo "$name" | awk '{print toupper(substr($0,1,1)) tolower(substr($0,2))}')
    echo -n "'$name',"
done
echo "];"
echo ""
echo "\$pokemonFr = ["
for url in $species; do
    # Nom français
    fr_name=$(curl -s "$url" | jq -r '.names[] | select(.language.name=="fr") | .name')
    fr_name=$(echo "$fr_name" | awk '{print toupper(substr($0,1,1)) substr($0,2)}')
    echo -n "'$fr_name',"
done
echo "];"
echo "?>"

