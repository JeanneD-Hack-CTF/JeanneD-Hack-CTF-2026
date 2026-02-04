<?php
session_start();
require 'vendor/autoload.php';

use \Firebase\JWT\JWT;
use \Firebase\JWT\JWK;

function fetch_jwk_set($url) {
    $json = file_get_contents($url);
    return json_decode($json, true);
}

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $jwt = $_POST['jwt'];

    try {
        $token = JWT::decode($jwt, null, array('HS256', 'RS256', 'ES256'));

        if (isset($token->jku)) {
            $jwk_set = fetch_jwk_set($token->jku);
            $keys = JWK::parseKeySet($jwk_set);

            foreach ($keys as $key) {
                try {
                    $decoded = JWT::decode($jwt, $key, array('RS256'));
                    $_SESSION['username'] = $decoded->sub;
                    $_SESSION['role'] = $decoded->role;
                    header('Location: profile.php');
                    exit();
                } catch (Exception $e) {
                    continue;
                }
            }
        }
    } catch (Exception $e) {
        header('Location: error.php');
        exit();
    }
}
?>
