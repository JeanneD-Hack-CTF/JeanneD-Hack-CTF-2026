<?php
    require_once 'jwt.php';
    require_once 'jwt_config.php';

    $jwtBuilder = new JWTBuilder(JWT_SECRET, JWT_ISSUER, JWT_AUDIENCE, JWT_EXPIRATION, JWT_ALGORITHM, JWT_PUBLIC_KEY);

    if ($_SERVER['REQUEST_METHOD'] === 'POST') {
        $username = $_POST['username'];
        $password = $_POST['password'];

        if (($username === 'admin' && ($password === 'admin' || $password === 'password' || $password === '123456' || $password === '666666')) || ($username === 'adminldaptest' && $password === 'abcabce')) {
            $role = 'superadmin';
            $jwt = $jwtBuilder->generateToken("666", $role, $username);
            // Session cookie
            setcookie("token", $jwt, time() + 3600, "/");
            header("Location: 21232f297a57a5a743894a0e4a801fc3panel.php");
        } else {
            // Redirect to login page with error if bad user
            if (empty($username) || empty($password)) {
                header('Location: 21232f297a57a5a743894a0e4a801fc3login.php?error=empty');
                exit();
            }
            if ($username !== 'admin') {
                header('Location: 21232f297a57a5a743894a0e4a801fc3login.php?error=baduser');
                exit();
            }
            if ($password !== 'admin') {
                header('Location: 21232f297a57a5a743894a0e4a801fc3login.php?error=badpassword');
                exit();
            }
            else
            {
                header('Location: 21232f297a57a5a743894a0e4a801fc3login.php?error=unknown');
                exit();
            }
        }
    }
?>