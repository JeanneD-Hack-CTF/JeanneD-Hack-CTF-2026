<!DOCTYPE html>
<html lang="fr">

<head>
    <meta charset="UTF-8">
    <title>Login</title>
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

    <div class="container">
        <img src="../../../img/logo_admin.png" alt="Logo">
        <h1>Login</h1>
        <form action="21232f297a57alogin_handler.php" method="POST">
            <label for="username">Username:</label><br>
            <input type="text" id="username" name="username" required><br><br>
            <label for="password">Password:</label><br>
            <input type="password" id="password" name="password" required><br><br>
            <input type="submit" value="Login">
        </form>
        <?php
        if (isset($_GET['error'])) {
            echo "<p style='color:red; text-align:center;'>Error : " . $_GET['error'] . "</p>";
        }
        ?>

    </div>
</body>

</html>
