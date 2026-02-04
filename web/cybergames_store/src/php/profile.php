<?php
require 'ldap-config.php';
require 'vendor/autoload.php';
require 'jwt/jwt.php';
require 'jwt/jwt_config.php';
use \Firebase\JWT\JWT;

$jwtBuilder = new JWTBuilder(JWT_SECRET, JWT_ISSUER, JWT_AUDIENCE, JWT_EXPIRATION);

$ldapconn = ldap_connect("ldap://localhost") or die ("Error in connection: " . ldap_error($ldapconn));

if (isset($_COOKIE['token'])) {
    $jwt = $_COOKIE['token'];
    $decodedPayload = $jwtBuilder->validateToken($jwt);

    $username = htmlspecialchars($decodedPayload['username']);
    $role = htmlspecialchars($decodedPayload['role']);
    $gender = htmlspecialchars($decodedPayload['gender']);

    // Si $username est null ou vide, on redirige l'utilisateur vers la page de connexion
    if (empty($username)) {
        # Redirect to login page
        header("Location: login.html?error=no_username");
        exit();
    }
    // Si $role est null ou vide, on redirige l'utilisateur vers la page de connexion

    ?>
        <!DOCTYPE html>
        <html lang="fr">
        <head>
            <meta charset="UTF-8">
            <title>Profil Utilisateur</title>
            <link rel="stylesheet" href="css/style.css">
        </head>
        <body>
            <header>
                <div class="header-container">
                    <h1>189aXA - CyberGames Store</h1>
                    <nav>
                        <a href="index.html">Accueil</a>
                        <a href="articles.html">Articles</a>
                        <a href="propos.html">A propos</a>
                        <a href="login.html">Connexion</a>
                    </nav>
                </div>
            </header>
            <div class="container">
                <?php
                    // Affichage de l'image de profil en fonction de l'username
                    if ($username == "P4l4d1n_1mp3r14l") {
                        echo "<img src=\"img/paladin.png\" alt=\"Profile Image\">";
                    }
                    elseif ($username == "arCANE_gu@Rd1An") {
                        echo "<img src=\"img/mage.png\" alt=\"Profile Image\">";
                    }
                    elseif ($username == "adminldaptest") {
                        echo "<img src=\"img/admin.png\" alt=\"Profile Image\">";
                        echo "<!-- <p> Le mot de passe est composé uniquement de lettres minuscules, essayez petit par petit, a, puis b, puis c, etc... </p> -->";
                    }
                    else {
                        if ($gender == "male") {
                            echo "<img src=\"img/male.png\" alt=\"Profile Image\">";
                        } else {
                            echo "<img src=\"img/female.png\" alt=\"Profile Image\">";
                        }
                    }
                ?>
                <h1>Bienvenue, <?php echo $username; ?> !</h1>
                <p>Droits : <?php 
                    if (empty($role)) {
                        # Echo in red
                        echo "<span style=\"color: red;\">Invalid credentials - no role</span>";
                    }
                    else {
                        echo $role;
                    }
                ?></p>
                <p>Bio : <?php
                if ($ldapconn) {
                    // Configuration du protocole LDAP
                    ldap_set_option($ldapconn, LDAP_OPT_PROTOCOL_VERSION, 3);
                    // LDAP bind with the admin credentials
                    $ldapbind = ldap_bind($ldapconn, "cn=admin,dc=example,dc=com", "admin05461afafafgds");
                
                    if ($ldapbind) {
                        // Requête LDAP vulnérable à l'injection
                        $filter = "(cn=$username)";
                        $ldapbase = "dc=example,dc=com";
                        $result = ldap_search($ldapconn, $ldapbase, $filter);
                        $entries = ldap_get_entries($ldapconn, $result);
                
                        if (!$result) {
                            echo "Error in search query: " . ldap_error($ldapconn);
                        }
                        else {
                            echo $entries[0]["sn"][1];
                        }
                        // echo "<h1>Entries: " . $entries["count"] . "</h1>";
                        // echo "<p>Username: " . $entries[0]["cn"][0] . "</p>";
                        // echo "<p>Password: " . $entries[0]["userPassword"][0] . "</p>";
                        // echo "<p>Role: " . $entries[0]["sn"][0] . "</p>";
                        // echo "<p>Mail: " . $entries[0]["mail"][0] . "</p>";
                
                        // echo "<p>Username: " . $entries[1]["cn"] . "</p>";
                    }
                }
                
                ?></p>
                <p> Langue : <?php
                    if (!$result) {
                        echo "Error in search query: " . ldap_error($ldapconn);
                    }
                    else {
                        echo $entries[0]["sn"][2];
                    }
                ?></p>

                <?php
                if ($role == "admin") {
                    # Read and write /tmp/flag.txt
                    // $flag = file_get_contents("/tmp/flag.txt");
                    // echo "<p>Flag : $flag</p>";
                    # Admin functionalities in /admin/ path
                    echo "<h2>Panel Admin</h2>";
                    # Login Admin
                    echo "<form action=\"admin/adafg541/21232f297a57a5a743894a0e4a801fc3login.php\" method=\"post\">";
                    echo "<input type=\"hidden\" name=\"username\" value=\"$username\">";
                    echo "<input type=\"hidden\" name=\"password\" value=\"$password\">";
                }
                ?>
            </div>
            <div>
                <a href="deconnexion.php">Déconnexion</a>
            </div>
        </body>
        </html>
    <?php
} else {
    header("Location: login.html?error=not_logged_in");
    exit();
}

?>
