<?php

$secretKey = '84006397748da2821f7ad4689a6efafb8cf653581f623d2eb2436ff2944735f1bf6751b899c9c4589555171940076c3e850d054d144305b003d7f96bd334cf9d';
$issuer = 'jwt-mania-part-2';
$audience = 'users';
$expirationTime = 3600; // Token valid for 1 hour

// Define constants for JWT tokens
define('JWT_SECRET', $secretKey);
define('JWT_ALGORITHM', 'HS256');
define('JWT_EXPIRATION', $expirationTime);
define('JWT_ISSUER', $issuer);
define('JWT_AUDIENCE', $audience);

?>