<?php require_once __DIR__ . '/header.php'; ?>
    <h1>Bienvenue Aventurier 👾</h1>
    <p>Entrez dans l'univers de World of ShellCraft, un MMORPG rétro où la maîtrise du shell est votre meilleure arme. ⭐️</p>
    <?php if (!isLoggedIn()): ?>
        <p><a href="/register.php">✨ Créez un compte</a> ou <a href="/login.php">🔑 connectez-vous</a> pour commencer.</p>
    <?php else: ?>
        <p>Heureux de vous revoir, <?php echo h(currentUser()); ?>. Visitez votre <a href="/profile.php">🧝 Profil</a>.</p>
    <?php endif; ?>
<?php require_once __DIR__ . '/footer.php'; ?>

