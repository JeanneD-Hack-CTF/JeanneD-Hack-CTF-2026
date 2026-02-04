<?php
require '/var/www/html/vendor/autoload.php';

use Firebase\JWT\JWT;
use Firebase\JWT\Key;

class JWTBuilder {
    private $secretKey;
    private $algorithm;
    private $issuer;
    private $audience;
    private $expirationTime;
    private $publicKey;

    public function __construct($secretKey, $issuer, $audience, $expirationTime = 3600, $algorithm = 'RS256', $publicKey = 'admin/adafg541/key/public.pem') {
        $this->secretKey = file_get_contents($secretKey);
        $this->algorithm = $algorithm;
        $this->issuer = $issuer;
        $this->audience = $audience;
        $this->expirationTime = $expirationTime;
        $this->publicKey = file_get_contents($publicKey);
    }

    public function generateToken($userId, $role = '', $username = 'user', $kid = 'admin/adafg541/key/public.pem') {
        $issuedAt = time();
        $expirationTime = $issuedAt + $this->expirationTime;
        
        $payload = [
            'iss' => $this->issuer,
            'aud' => $this->audience,
            'iat' => $issuedAt,
            'exp' => $expirationTime,
            'sub' => $userId,
            'role' => $role,
            'username' => $username,
            'kid' => $kid
        ];

        if ($this->algorithm === 'RS256') {
            $jwt = JWT::encode($payload, $this->secretKey, $this->algorithm);
            return $jwt;
        }
        elseif ($this->algorithm === 'HS256') {
            $jwt = JWT::encode($payload, $this->publicKey, $this->algorithm);
            return $jwt;
        }
        else {
            return false;
        }
    }

    public function validateToken($token, $algorithm = 'RS256') {
        try {
            $decoded = JWT::decode($token, new Key($this->publicKey, $algorithm), array($algorithm));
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

?>
