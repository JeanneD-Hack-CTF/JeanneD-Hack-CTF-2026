<?php
require_once __DIR__ . '/config.php';
$error = '';
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $username = trim($_POST['username'] ?? '');
    $password = $_POST['password'] ?? '';
    if ($username === '' || strlen($password) < 6) {
        $error = "Nom d'utilisateur requis et mot de passe ≥ 6 caractères";
    } else {
        $users = loadUsers();
        if (isset($users[$username])) {
            $error = "Nom d'utilisateur déjà pris";
        } else {
            $users[$username] = [
                'password' => password_hash($password, PASSWORD_DEFAULT),
                'avatar' => ''
            ];
            if (saveUsers($users)) {
                $_SESSION['user'] = $username;
                header('Location: /profile.php');
                exit;
            } else {
                $error = "Erreur d'enregistrement des utilisateurs.";
            }
        }
    }
}
?>
<?php require_once __DIR__ . '/header.php'; ?>
<h1>✨ Inscription</h1>
<?php if ($error): ?><p style="color:#ff6b6b;"><?php echo h($error); ?></p><?php endif; ?>
<form method="post">
    <input type="text" name="username" placeholder="Nom d'utilisateur" required>
    <input type="password" name="password" placeholder="Mot de passe (≥ 6)" required>
    <input type="submit" value="Créer le compte">
    <p>Déjà inscrit ? <a href="/login.php">Connectez-vous</a></p>
</form>
<?php require_once __DIR__ . '/footer.php'; ?>

