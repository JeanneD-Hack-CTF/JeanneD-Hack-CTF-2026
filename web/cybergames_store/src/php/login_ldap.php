<?php
require 'ldap-config.php';
require 'vendor/autoload.php';
require 'jwt/jwt.php';
require 'jwt/jwt_config.php';
use \Firebase\JWT\JWT;

$jwtBuilder = new JWTBuilder(JWT_SECRET, JWT_ISSUER, JWT_AUDIENCE, JWT_EXPIRATION);

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $username = $_POST['username'];
    $password = $_POST['password'];

    $ldaprdn  = 'cn=' . $username . ',dc=example,dc=com';
    $ldappass = $password;

    // Connexion au serveur LDAP avec les identifiants de l'admin
    $ldapconn = ldap_connect("ldap://localhost") or die ("Error in connection: " . ldap_error($ldapconn));

    if ($ldapconn) {
        // Configuration du protocole LDAP
        ldap_set_option($ldapconn, LDAP_OPT_PROTOCOL_VERSION, 3);
        // LDAP bind with the admin credentials
        $ldapbind = ldap_bind($ldapconn, "cn=admin,dc=example,dc=com", "admin05461afafafgds");

        if ($ldapbind) {
            // Requête LDAP vulnérable à l'injection
            $filter = "(&(cn=$username)(mail=$ldappass))";
            $ldapbase = "dc=example,dc=com";
            $result = ldap_search($ldapconn, $ldapbase, $filter);
            if (!$result) {
                header('Location: login.html');
            }
            $entries = ldap_get_entries($ldapconn, $result);

            // echo "<h1>Entries: " . $entries["count"] . "</h1>";
            // echo "<p>Username: " . $entries[0]["cn"][0] . "</p>";
            // echo "<p>Password: " . $entries[0]["userPassword"][0] . "</p>";
            // echo "<p>Role: " . $entries[0]["sn"][0] . "</p>";
            // echo "<p>Mail: " . $entries[0]["mail"][0] . "</p>";

            // echo "<p>Username: " . $entries[1]["cn"] . "</p>";

            if ($entries["count"] > 0) {
                // Vérification du mot de passe
                // echo "<h1>Welcome, " . $entries[0]["cn"][0] . "!</h1>";
                $role = $entries[0]["sn"][0];
                $jwt = $jwtBuilder->generateToken("1546", $role, $entries[0]["cn"][0]);
                setcookie("token", $jwt, time() + 3600, "/");
                header("Location: profile.php");
            } else {
                header('Location: login.html');
                // echo "<h1>Entries: " . $entries["count"] . "</h1>";
            }
        } else {
            header('Location: login.html');
            // echo "<h1>Entries: " . $entries["count"] . "</h1>";
        }
    }
}
else {
    header('Location: login.html');
}
?>
