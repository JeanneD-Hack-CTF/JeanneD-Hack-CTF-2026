<?php
// Basic app configuration and helpers

if (session_status() === PHP_SESSION_NONE) {
    session_start();
}

// Paths
$APP_ROOT = __DIR__;
$DATA_DIR = __DIR__ . '/data';
$UPLOAD_DIR = __DIR__ . '/avatars';

if (!is_dir($DATA_DIR)) {
    @mkdir($DATA_DIR, 0777, true);
}
if (!is_dir($UPLOAD_DIR)) {
    @mkdir($UPLOAD_DIR, 0777, true);
}

$USERS_FILE = $DATA_DIR . '/users.json';

function loadUsers() {
    global $USERS_FILE;
    if (!file_exists($USERS_FILE)) {
        return [];
    }
    $json = file_get_contents($USERS_FILE);
    $data = json_decode($json, true);
    return is_array($data) ? $data : [];
}

function saveUsers($users) {
    global $USERS_FILE;
    $encoded = json_encode($users, JSON_PRETTY_PRINT | JSON_UNESCAPED_SLASHES);
    if ($encoded === false) {
        return false;
    }
    return file_put_contents($USERS_FILE, $encoded) !== false;
}

function currentUser() {
    return isset($_SESSION['user']) ? $_SESSION['user'] : null;
}

function isLoggedIn() {
    return currentUser() !== null;
}

function requireLogin() {
    if (!isLoggedIn()) {
        header('Location: /login.php');
        exit;
    }
}

function h($str) {
    return htmlspecialchars($str, ENT_QUOTES | ENT_SUBSTITUTE, 'UTF-8');
}

