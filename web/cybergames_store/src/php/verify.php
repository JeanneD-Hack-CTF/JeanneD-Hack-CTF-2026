<?php

function base64UrlDecode($input) {
    $remainder = strlen($input) % 4;
    if ($remainder) {
        $addlen = 4 - $remainder;
        $input .= str_repeat('=', $addlen);
    }
    return base64_decode(strtr($input, '-_', '+/'));
}

if (isset($_COOKIE['token'])) {
    $jwt = $_COOKIE['token'];
    $tokenParts = explode('.', $jwt);
    $payload = base64UrlDecode($tokenParts[1]);
    $decodedPayload = json_decode($payload, true);

    $username = htmlspecialchars($decodedPayload['username']);
    $role = htmlspecialchars($decodedPayload['role']);

    ?>
    <!DOCTYPE html>
    <html lang="fr">
    <head>
        <meta charset="UTF-8">
        <title>Profil Utilisateur</title>
        <link rel="stylesheet" href="../css/style.css">
    </head>
    <body>
        <div class="container">
            <img src="../img/profile.png" alt="Profile Image">
            <h1>Bienvenue, <?php echo $username; ?>!</h1>
            <p>Rôle : <?php echo $role; ?></p>
            <?php
            if ($role == "admin") {
                echo "<p>Flag : CTF{admin_access_granted}</p>";
            }
            ?>
        </div>
    </body>
    </html>
    <?php
} else {
    echo "Vous devez vous connecter d'abord.";
}
?>
