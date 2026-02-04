<!DOCTYPE html>
<html lang="fr">

<head>
    <meta charset="UTF-8">
    <title>Admin panel</title>
    <link rel="stylesheet" href="../../css/style.css">
</head>

<body>
    <header>
        <div class="header-container">
            <h1>189aXA - CyberGames Store</h1>
            <nav>
                <a href="../../index.html">Accueil</a>
                <a href="../../articles.html">Articles</a>
                <a href="../../propos.html">A propos</a>
                <a href="../../login.html">Connexion</a>
                <a href="21232f297a57a5a743894a0e4a801fc3login.php">Admin connexion</a>
                <a href="21232f297a57a5a743894a0e4a801fc3panel.php">Admin panel</a>
            </nav>
        </div>
    </header>

    <?php
    require_once 'jwt.php';
    require_once 'jwt_config.php';    

    $jwtBuilder = new JWTBuilder(JWT_SECRET, JWT_ISSUER, JWT_AUDIENCE, JWT_EXPIRATION, JWT_ALGORITHM, JWT_PUBLIC_KEY);

    function base64UrlDecode($data)
    {
        $urlDecodedString = strtr($data, '-_', '+/');
        $paddedLength = strlen($urlDecodedString) % 4;
        if ($paddedLength) {
            $urlDecodedString .= str_repeat('=', 4 - $paddedLength);
        }
        return base64_decode($urlDecodedString);
    }

    if (isset($_COOKIE['token'])) {
        $jwt = $_COOKIE['token'];
        // Decode the JWT
        // Get algorithm
        $tokenParts = explode('.', $jwt);
        $header = base64UrlDecode($tokenParts[0]);
        $decodedHeader = json_decode($header, true);
        $algorithm = $decodedHeader['alg'];

        // Validate the JWT
        $decodedPayload = $jwtBuilder->validateToken($jwt, $algorithm);

        $username = htmlspecialchars($decodedPayload['username']);
        $role = htmlspecialchars($decodedPayload['role']);
        
        // If $username is null or empty, echo an error message
        if (empty($username)) {
            echo "<p style='color:red; text-align:center;'>Invalid credentials - no username</p>";
        }// If $role is null or empty or not admin, echo an error message
        elseif (empty($role) || ($role != "superadmin" && $role != "xmladmin" && $role != "ldapadmin" && $role != "sqladmin")) {
            echo "<p style='color:red; text-align:center;'>Invalid credentials - no role</p>";
        }
        // If $role is admin, display the admin panel
        else {
            ?>
            <div class="container">
                <img src="../../../img/logo.png" alt="Logo">
                <h1>Admin panel</h1>

                <!-- Part 1 : SQL Panel with role sqladmin -->
                <h2> SQL Panel </h2>
                <?php
                if ($role == "sqladmin") {
                    echo "<a href='sql/admin_sql_panel.php'>SQL Admin Panel</a>";
                }
                else {
                    echo "<p style='color:red; text-align:center;'>You must have the role sqladmin to access this panel</p>";
                }
                ?>

                <!-- Part 2 : XML Panel with role xmladmin -->

                <h2> XML Panel </h2>
                 <?php
                if ($role == "xmladmin") {
                    echo "<a href='xml/admin_xml_panel.php'>XML Admin Panel</a>";
                }
                else {
                    echo "<p style='color:red; text-align:center;'>You must have the role xmladmin to access this panel</p>";
                }
                ?>

                <!-- Part 3 : LDAP Panel with role ldapadmin -->
                <h2> LDAP Panel </h2>
                <?php
                if ($role == "ldapadmin") {
                    echo "<a href='ldap/admin_ldap_panel.php'>LDAP Admin Panel</a>";
                }
                else {
                    echo "<p style='color:red; text-align:center;'>You must have the role ldapadmin to access this panel</p>";
                }
                ?>

            </div>
            <?php
        }
    } else {
        // Error message if the token is not set
        echo "<p style='color:red; text-align:center;'>You must login first in admin login</p>";
    }
    ?>

</body>

</html>
