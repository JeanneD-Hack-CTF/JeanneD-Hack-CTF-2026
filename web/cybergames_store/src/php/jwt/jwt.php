<?php
session_start();
require 'vendor/autoload.php';

use Firebase\JWT\JWT;
use Firebase\JWT\Key;

class JWTBuilder {
    private $secretKey;
    private $algorithm;
    private $issuer;
    private $audience;
    private $expirationTime;

    public function __construct($secretKey, $issuer, $audience, $expirationTime = 3600, $algorithm = 'HS256') {
        $this->secretKey = $secretKey;
        $this->algorithm = $algorithm;
        $this->issuer = $issuer;
        $this->audience = $audience;
        $this->expirationTime = $expirationTime;
    }

    public function generateToken($userId, $role = '', $username = 'user') {
        $issuedAt = time();
        $expirationTime = $issuedAt + $this->expirationTime;
        
        $payload = [
            'iss' => $this->issuer,
            'aud' => $this->audience,
            'iat' => $issuedAt,
            'exp' => $expirationTime,
            'sub' => $userId,
            'role' => $role,
            'username' => $username
        ];

        $jwt = JWT::encode($payload, $this->secretKey, $this->algorithm);
        return $jwt;
    }

    public function validateToken($token) {
        try {
            $decoded = JWT::decode($token, new Key($this->secretKey, $this->algorithm));
            return (array) $decoded;
        } catch (Exception $e) {
            return false;
        }
    }

    public function validateTokenWithUsername($token, $username) {
        # Use the validateToken method to validate the token
        $decoded = $this->validateToken($token);
        # If username is not set or empty, return false
        if (!isset($decoded['username']) || empty($decoded['username'])) {
            return false;
        }
        # If the username in the token is different from the provided username, return false
        if ($decoded['username'] !== $username) {
            return false;
        }
        return $decoded;
    }
}

// // Configuration
// $secretKey = 'your-secret-key';
// $issuer = 'your-issuer';
// $audience = 'your-audience';
// $expirationTime = 3600; // Token valid for 1 hour

// // Create JWTBuilder instance
// $jwtBuilder = new JWTBuilder($secretKey, $issuer, $audience, $expirationTime);

// // Generate a token for the user with ID 1
// $userId = 1;
// $token = $jwtBuilder->generateToken($userId);

// // Store token in session
// $_SESSION['jwt_token'] = $token;

// // Example of token validation
// $decodedToken = $jwtBuilder->validateToken($_SESSION['jwt_token']);
// if ($decodedToken) {
//     echo 'Token is valid. User ID: ' . $decodedToken['sub'];
// } else {
//     echo 'Invalid token.';
// }
?>
