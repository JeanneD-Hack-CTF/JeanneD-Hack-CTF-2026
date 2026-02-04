<?php
require_once __DIR__ . '/config.php';
$error = '';
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $username = trim($_POST['username'] ?? '');
    $password = $_POST['password'] ?? '';
    $users = loadUsers();
    if (isset($users[$username]) && password_verify($password, $users[$username]['password'])) {
        $_SESSION['user'] = $username;
        header('Location: /index.php');
        exit;
    } else {
        $error = "Identifiants invalides";
    }
}
?>
<?php require_once __DIR__ . '/header.php'; ?>
<h1>🔑 Connexion</h1>
<?php if ($error): ?><p style="color:#ff6b6b;"><?php echo h($error); ?></p><?php endif; ?>
<form method="post">
    <input type="text" name="username" placeholder="Nom d'utilisateur" required>
    <input type="password" name="password" placeholder="Mot de passe" required>
    <input type="submit" value="Se connecter">
    <p>Pas de compte ? <a href="/register.php">Inscrivez-vous</a></p>
</form>
<?php require_once __DIR__ . '/footer.php'; ?>

