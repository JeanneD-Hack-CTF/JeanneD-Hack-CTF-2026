// AES encryption implementation for client side
let USER_KEY = null;

const crypto = {
    // Set the user key
    setKey(key) {
        USER_KEY = key;
    },

    // Pad key to 32 bytes (for AES-256)
    padKey(key) {
        const bytes = new TextEncoder().encode(key);
        const padded = new Uint8Array(32);
        padded.set(bytes.slice(0, 32));
        return padded;
    },
    // Convert string to bytes array
    stringToBytes(str) {
        return new TextEncoder().encode(str);
    },

    // Convert bytes array to string
    bytesToString(bytes) {
        return new TextDecoder().decode(bytes);
    },

    // Convert string to base64
    toBase64(str) {
        return btoa(str);
    },

    // Convert base64 to string
    fromBase64(str) {
        return atob(str);
    },

    // Import key for WebCrypto API
    async getKey() {
        if (!USER_KEY) {
            throw new Error('No key set');
        }
        return await window.crypto.subtle.importKey(
            'raw',
            this.padKey(USER_KEY),
            { name: 'AES-CBC' },
            false,
            ['encrypt', 'decrypt']
        );
    },

    // Encrypt data
    async encrypt(data) {
        const key = await this.getKey();
        const iv = window.crypto.getRandomValues(new Uint8Array(16));
        const encrypted = await window.crypto.subtle.encrypt(
            { name: 'AES-CBC', iv },
            key,
            this.stringToBytes(data)
        );
        
        // Combine IV and encrypted data
        const combined = new Uint8Array(iv.length + encrypted.byteLength);
        combined.set(iv);
        combined.set(new Uint8Array(encrypted), iv.length);
        
        return this.toBase64(String.fromCharCode(...combined));
    },

    // Decrypt data
    async decrypt(encryptedData) {
        try {
            const key = await this.getKey();
            const data = new Uint8Array(
                [...this.fromBase64(encryptedData)].map(c => c.charCodeAt(0))
            );
            
            // Split IV and encrypted data
            const iv = data.slice(0, 16);
            const ciphertext = data.slice(16);
            
            const decrypted = await window.crypto.subtle.decrypt(
                { name: 'AES-CBC', iv },
                key,
                ciphertext
            );
            
            return this.bytesToString(new Uint8Array(decrypted));
        } catch (e) {
            console.error('Decryption error:', e);
            return '';
        }
    }
};