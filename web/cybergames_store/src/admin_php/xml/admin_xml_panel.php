<!DOCTYPE html>
<html lang="fr">

<head>
    <meta charset="UTF-8">
    <title>XML Admin panel</title>
    <link rel="stylesheet" href="../../../css/style.css">
</head>

<body>
    <header>
        <div class="header-container">
            <h1>189aXA - CyberGames Store</h1>
            <nav>
                <a href="../../../index.html">Accueil</a>
                <a href="../../../articles.html">Articles</a>
                <a href="../../../propos.html">A propos</a>
                <a href="../../../login.html">Connexion</a>
                <a href="../21232f297a57a5a743894a0e4a801fc3login.php">Admin connexion</a>
                <a href="../21232f297a57a5a743894a0e4a801fc3panel.php">Admin panel</a>
                <a href="admin_xml_panel.php">XML</a>
            </nav>
        </div>
    </header>

    <?php
    require_once '../jwt.php';
    require_once '../jwt_config.php';    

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
                <h1>XML Admin panel</h1>
                <!-- Part 1 : XML Panel with role xmladmin -->
                 <?php
                if ($role == "xmladmin") {
                    echo "<h2> XML Panel </h2>";
                    echo "<p> Welcome to the XML Admin Panel</p>";
                    echo '<div class="xml-panel">
                    <form action="admin_xml_panel.php" method="post">
                    <textarea id="xmldata" name="xmldata" rows="10" cols="50"><!--?xml version="1.0" ?-->
    <flagInfo>
     <JDHACK>JDHACK{J0urn3y_Thr0ugh_JWT_Darkn3ss}</firstName>
     <COMMENT>Ce challenge est bien non ?</COMMENT>
    </flagInfo>
    </textarea><br>
                    <button type="submit">Soumettre</button>
                </form>
                <br>' ?> 
                <?php
                if ($_SERVER['REQUEST_METHOD'] == 'POST' && isset($_POST['xmldata'])) {
                    libxml_disable_entity_loader(false);
                    $xmlContent = $_POST['xmldata'];
    
                    // // // Parse and process the XML
                    // // $dom = new DOMDocument();
                    // // $dom->loadXML($xmlContent, LIBXML_NOENT | LIBXML_DTDLOAD);
    
                    // // // Extract data from the XML
                    // // $xml = simplexml_import_dom($dom);
    
                    $firstName = "En";
                    $lastName = "Construction";
    
                    echo "<h2>Résultat des données XML :</h2>";
                    echo "<p>Nom complet : " . htmlspecialchars($firstName) . " " . htmlspecialchars($lastName) . "</p>";
                }
                else {
                    echo "<p style='color:red; text-align:center;'>You must submit an XML data</p>";
                }
                ?>

            </div>
            <?php
            }
            else {
                echo "<p style='color:red; text-align:center;'>You must have the role xmladmin to access this panel</p>";
            }
        }
    } else {
        // Error message if the token is not set
        echo "<p style='color:red; text-align:center;'>You must login first in admin login</p>";
    }
    ?>

</body>

</html>
