<!DOCTYPE html>
<html>
<head>
    <title>Redirecting...</title>
</head>
<body>
    <?php
    if ($_SERVER['REQUEST_METHOD'] === 'POST') {
        $loginType = $_POST['login_type'];
        $username = $_POST['username'];
        $password = $_POST['password'];

        if ($loginType === 'classic') {
            $action = 'login_classic.php';
        } elseif ($loginType === 'ldap') {
            $action = 'login_ldap.php';
        } else {
            header('Location: error.php');
            exit();
        }
        echo '<form id="redirectForm" method="POST" action="' . $action . '">';
        echo '<input type="hidden" name="username" value="' . htmlspecialchars($username, ENT_QUOTES) . '">';
        echo '<input type="hidden" name="password" value="' . htmlspecialchars($password, ENT_QUOTES) . '">';
        echo '<input type="hidden" name="login_type" value="' . htmlspecialchars($loginType, ENT_QUOTES) . '">';
        echo '</form>';
        echo '<script type="text/javascript">document.getElementById("redirectForm").submit();</script>';
    }
    ?>
</body>
</html>
