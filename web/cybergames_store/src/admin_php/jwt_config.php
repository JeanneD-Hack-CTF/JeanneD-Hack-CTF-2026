<?php

$secretKey = '/var/www/html/admin/adafg541/6yLOP9hzyTdjMfM7V36Cupq4umBOCWPCCorXk1BDt3qSOCfUi.pem';
$issuer = 'jwt-mania-part-2';
$audience = 'users';
$expirationTime = 3600; // Token valid for 1 hour

// Define constants for JWT tokens
define('JWT_SECRET', $secretKey);
define('JWT_ALGORITHM', 'RS256');
define('JWT_EXPIRATION', $expirationTime);
define('JWT_ISSUER', $issuer);
define('JWT_AUDIENCE', $audience);
define('JWT_PUBLIC_KEY', '/var/www/html/admin/adafg541/key/public.pem');

?>