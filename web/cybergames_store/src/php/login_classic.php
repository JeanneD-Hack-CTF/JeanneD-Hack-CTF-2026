<?php
require 'vendor/autoload.php';
require 'jwt/jwt.php';
require 'jwt/jwt_config.php';
use \Firebase\JWT\JWT;

$jwtBuilder = new JWTBuilder(JWT_SECRET, JWT_ISSUER, JWT_AUDIENCE, JWT_EXPIRATION);

setcookie("token", "eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJudWxsIjpudWxsfQ.4a6glt_R3pnA6LNl4xntcktotSNKN-uOyobholR85NQ", time() + 3600, "/");

if ($_SERVER['REQUEST_METHOD'] == 'POST') {
    $username = $_POST['username'];
    $password = $_POST['password'];

    if ($username == 'jeanne154a@aa' && $password == 'Pa$Sw0RdD1@!aabaaaaacvzrsga') {
        # Build token
        $jwt = $jwtBuilder->generateToken("1544", 'admin', 'jeanne154a@aa');

        setcookie("token", $jwt, time() + 3600, "/");

        header("Location: profile.php");
        exit();
    } else {
        header("Location: login.html");
        exit();
    }
} else {
    header("Location: login.html");
    exit();
}
