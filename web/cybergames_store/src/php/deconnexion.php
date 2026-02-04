<?php

// Start the session
session_start();

// Delete the session cookie
setcookie("token", '', time() - 3600, '/');

// Delete $_COOKIE['token']
unset($_COOKIE['token']);

// Destroy the session
session_destroy();

// Redirect to the login page
header("Location: login.html");
exit;

?>