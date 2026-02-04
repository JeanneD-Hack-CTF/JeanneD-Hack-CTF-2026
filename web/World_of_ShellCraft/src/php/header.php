<?php require_once __DIR__ . '/config.php'; ?>
<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>World of ShellCraft ⚔️</title>
    <link rel="icon" href="/favicon.ico" />
    <link rel="stylesheet" href="/css/style.css" />
    <link href="https://fonts.googleapis.com/css2?family=Cinzel:wght@400;600;700&family=Uncial+Antiqua&display=swap" rel="stylesheet">
</head>
<body<?php if (isset($isGamePage) && $isGamePage): ?> class="game-page"<?php endif; ?>>
    <header>
        <div class="header-container">
            <h1>World of ShellCraft ⚔️🐉</h1>
            <nav>
                <a href="/index.php">🏰 Accueil</a>
                <a href="/about.php">📜 À propos</a>
                <a href="/leaderboard.php">🏆 Leaderboard</a>
                <a href="/game.php">🗡️ Le Jeu</a>
                <?php if (isLoggedIn()): ?>
                    <a href="/profile.php">Profil</a>
                    <a href="/logout.php">Déconnexion</a>
                <?php else: ?>
                    <a href="/login.php">Connexion</a>
                    <a href="/register.php">Inscription</a>
                <?php endif; ?>
            </nav>
        </div>
    </header>
    <main class="<?php echo (isset($isGamePage) && $isGamePage) ? 'game-container' : 'container'; ?>">

