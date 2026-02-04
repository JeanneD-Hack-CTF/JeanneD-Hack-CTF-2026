<?php
/**
 * RCE wrapper pour le dossier /avatars.
 *
 * Idée : si un script PHP est exécuté depuis /avatars,
 * on renvoie le flag et on stoppe immédiatement l'exécution
 * sans jamais lancer le code uploadé par le joueur.
 */

// ⚠️ Le flag sera mis ici manuellement lors du déploiement
$flag = 'JDHACK{KACHOW_yOu_4RE_sO_F4St!}';

// Ne déclencher que pour les scripts dans /avatars
$script = $_SERVER['SCRIPT_FILENAME'] ?? '';
if (strpos($script, '/avatars/') !== false) {
    header('Content-Type: text/plain; charset=utf-8');
    echo "Woah, you were so fast, you deserve a flag !! \n{$flag}\n";
    exit;
}

