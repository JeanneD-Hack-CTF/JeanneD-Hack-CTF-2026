const API_BASE = 'api';

let gameState = {
    guesses_remaining: 3,
    guesses: [],
    game_won: false,
    game_over: false,
    target_pokemon: null
};

let currentLanguage = 'en';
let gameStartTime = null;
let gameDurationInterval = null;

// Translations
const translations = {
    en: {
        title: 'Guess My Pokemon !',
        subtitle: 'Can you guess the Pokemon in 3 tries?',
        guessesLabel: 'Guesses Remaining:',
        targetLabel: 'The Pokemon was:',
        guessesTitle: 'Your Guesses:',
        hintTitle: '🔐 Encrypted Hint:',
        uptimeTitle: '⏱️ Game Duration:',
        flagTitle: '🏆 Flag:',
        guessPlaceholder: 'Enter Pokemon name…',
        guessBtn: 'Guess!',
        newGameBtn: '🔄 New Game',
        loading: 'Loading…',
        errorLoading: 'Error loading game state',
        errorConnecting: 'Error connecting to server',
        errorSubmitting: 'Error submitting guess',
        errorStarting: 'Error starting new game',
        errorOccurred: 'An error occurred',
        newGameStarted: 'New game started!',
        emptyGuess: 'Please enter a Pokemon name!',
        errorChangingLanguage: 'Error changing language',
        securityCheck: 'Security check…'
    },
    fr: {
        title: 'Guess My Pokemon !',
        subtitle: 'Pouvez-vous deviner le Pokémon en 3 essais ?',
        guessesLabel: 'Tentatives restantes :',
        targetLabel: 'Le Pokémon était :',
        guessesTitle: 'Vos tentatives :',
        hintTitle: '🔐 Indice chiffré :',
        uptimeTitle: '⏱️ Durée de la partie :',
        flagTitle: '🏆 Flag :',
        guessPlaceholder: 'Entrez un nom de Pokémon…',
        guessBtn: 'Deviner !',
        newGameBtn: '🔄 Nouvelle partie',
        loading: 'Chargement…',
        errorLoading: 'Erreur lors du chargement de l\'état du jeu',
        errorConnecting: 'Erreur de connexion au serveur',
        errorSubmitting: 'Erreur lors de l\'envoi de la tentative',
        errorStarting: 'Erreur lors du démarrage d\'une nouvelle partie',
        errorOccurred: 'Une erreur s\'est produite',
        newGameStarted: 'Nouvelle partie démarrée !',
        emptyGuess: 'Veuillez entrer un nom de Pokémon !',
        errorChangingLanguage: 'Erreur lors du changement de langue',
        securityCheck: 'Vérification de sécurité…'
    }
};

function updateUIText() {
    const t = translations[currentLanguage];
    document.getElementById('title').textContent = t.title;
    document.getElementById('subtitle').textContent = t.subtitle;
    document.getElementById('guesses-label').textContent = t.guessesLabel;
    document.getElementById('target-label').textContent = t.targetLabel;
    document.getElementById('guesses-title').textContent = t.guessesTitle;
    document.getElementById('hint-title').textContent = t.hintTitle;
    document.getElementById('uptime-title').textContent = t.uptimeTitle;
    document.getElementById('flag-title').textContent = t.flagTitle;
    document.getElementById('guess-input').placeholder = t.guessPlaceholder;
    document.getElementById('guess-btn').textContent = t.guessBtn;
    document.getElementById('new-game-btn').textContent = t.newGameBtn;
    document.getElementById('loading').textContent = t.loading;
}

function formatDuration(seconds) {
    const totalSeconds = Math.floor(seconds);
    const hours = Math.floor(totalSeconds / 3600);
    const minutes = Math.floor((totalSeconds % 3600) / 60);
    const secs = totalSeconds % 60;
    return `${String(hours).padStart(2, '0')}:${String(minutes).padStart(2, '0')}:${String(secs).padStart(2, '0')}`;
}

function updateGameDurationDisplay() {
    if (gameStartTime === null) return;
    
    const now = Math.floor(Date.now() / 1000); // Current time in seconds (int)
    const duration = now - gameStartTime;
    document.getElementById('uptime-value').textContent = formatDuration(duration);
}

async function loadGameDuration() {
    try {
        const response = await fetch(`${API_BASE}/uptime`);
        const data = await response.json();
        if (data.success && data.game_start_timestamp !== undefined && data.game_start_timestamp > 0) {
            // game_start_timestamp is already an int (Unix timestamp in seconds)
            gameStartTime = parseInt(data.game_start_timestamp, 10);
            
            // Update display immediately
            updateGameDurationDisplay();
            
            // Update every second
            if (gameDurationInterval) {
                clearInterval(gameDurationInterval);
            }
            gameDurationInterval = setInterval(updateGameDurationDisplay, 1000);
        }
    } catch (error) {
        console.error('Error loading game duration:', error);
    }
}

function updateLanguageButtons() {
    document.getElementById('lang-en').classList.toggle('active', currentLanguage === 'en');
    document.getElementById('lang-fr').classList.toggle('active', currentLanguage === 'fr');
}

// Load game state on page load
window.addEventListener('DOMContentLoaded', () => {
    loadLanguage();
    loadGameState();
    loadGameDuration();
    
    // Allow Enter key to submit guess
    document.getElementById('guess-input').addEventListener('keypress', (e) => {
        if (e.key === 'Enter') {
            submitGuess();
        }
    });
});

async function loadLanguage() {
    try {
        const response = await fetch(`${API_BASE}/language`);
        const data = await response.json();
        if (data.success) {
            currentLanguage = data.language;
            updateUIText();
            updateLanguageButtons();
        }
    } catch (error) {
        console.error('Error loading language:', error);
    }
}

async function changeLanguage(lang) {
    if (lang === currentLanguage) return;
    
    try {
        showLoading(true);
        const response = await fetch(`${API_BASE}/language`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify({ language: lang })
        });
        
        const data = await response.json();
        if (data.success) {
            currentLanguage = lang;
            updateUIText();
            updateLanguageButtons();
            // Reload game state to get translated Pokemon names
            await loadGameState();
        } else {
            const t = translations[currentLanguage];
            showMessage(data.error || t.errorChangingLanguage, 'error');
        }
    } catch (error) {
        const t = translations[currentLanguage];
        showMessage(t.errorChangingLanguage, 'error');
        console.error('Error:', error);
    } finally {
        showLoading(false);
    }
}

// Proof of work animation
const powOverlay = document.getElementById('pow-overlay');
const powText = document.getElementById('pow-text');

function showPoWAnimation() {
    powText.textContent = translations[currentLanguage].securityCheck;
    powOverlay.style.visibility = "visible";
}

function hidePoWAnimation() {
    powOverlay.style.visibility = "hidden";
}

let powWorker = null;

// PoW solving, use WASM for faster computing
function solvePoW(challenge, difficulty) {
    // Use a Web Worker to avoid thread UI blocking
    return new Promise((resolve, reject) => {
        powWorker = new Worker('/assets/js/pow.worker.js', { type: 'classic' });

        showPoWAnimation();

        powWorker.onmessage = (e) => {
            hidePoWAnimation();
            powWorker.terminate();
            powWorker = null;

            resolve(e.data);
        };

        powWorker.onerror = (err) => {
            hidePoWAnimation();
            powWorker.terminate();
            powWorker = null;

            reject(err);
        };

        powWorker.postMessage({ challenge, difficulty });
    });
}

async function loadGameState() {
    try {
        showLoading(true);
        const response = await fetch(`${API_BASE}/game`);
        const data = await response.json();
        
        if (data.success) {
            gameState = data.game;
            if (data.language && data.language !== currentLanguage) {
                currentLanguage = data.language;
                updateUIText();
                updateLanguageButtons();
            }
            
            // Update game duration if available
            if (data.game_duration_seconds !== undefined && data.game_start_timestamp !== undefined && data.game_start_timestamp > 0) {
                // game_start_timestamp is already an int (Unix timestamp in seconds)
                gameStartTime = parseInt(data.game_start_timestamp, 10);
                updateGameDurationDisplay();
                
                // Start interval if not already started
                if (!gameDurationInterval) {
                    gameDurationInterval = setInterval(updateGameDurationDisplay, 1000);
                }
            }
            
            updateUI();
        } else {
            const t = translations[currentLanguage];
            showMessage(t.errorLoading, 'error');
        }
    } catch (error) {
        const t = translations[currentLanguage];
        showMessage(t.errorConnecting, 'error');
        console.error('Error:', error);
    } finally {
        showLoading(false);
    }
}

async function submitGuess() {
    const input = document.getElementById('guess-input');
    const guess = input.value.trim();
    const t = translations[currentLanguage];
    
    if (!guess) {
        showMessage(t.emptyGuess, 'error');
        return;
    }

    try {
        // Proof-of-work solve
        const challengeResponse = await fetch('/api/pow-challenge');
        const challengeData = await challengeResponse.json();

        const pow = await solvePoW(
            challengeData.challenge,
            challengeData.difficulty
        );

        showLoading(true);
        const response = await fetch(`${API_BASE}/guess`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify({
                guess: guess,
                pow: {
                    challenge: challengeData.challenge,
                    nonce: pow.nonce,
                    hash: pow.hash
                }
            })
        });

        const data = await response.json();
        
        if (data.success) {
            gameState = data.game;
            
            // Display flag if present
            if (data.flag) {
                document.getElementById('flag-value').textContent = data.flag;
                document.getElementById('flag-display').style.display = 'block';
            }
            
            showMessage(data.message, data.correct ? 'success' : 'hint');
            input.value = '';
            updateUI();
        } else {
            showMessage(data.error || t.errorOccurred, 'error');
        }
    } catch (error) {
        showMessage(t.errorSubmitting, 'error');
        console.error('Error:', error);
    } finally {
        showLoading(false);
        input.focus();
    }
}

async function startNewGame() {
    const t = translations[currentLanguage];
    try {
        // Proof-of-work solve
        const challengeResponse = await fetch('/api/pow-challenge');
        const challengeData = await challengeResponse.json();

        const pow = await solvePoW(
            challengeData.challenge,
            challengeData.difficulty
        );

        showLoading(true);
        const response = await fetch(`${API_BASE}/new`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify({
                pow: {
                    challenge: challengeData.challenge,
                    nonce: pow.nonce,
                    hash: pow.hash
                }
            })
        });

        const data = await response.json();
        
        if (data.success) {
            gameState = data.game;
            if (data.language && data.language !== currentLanguage) {
                currentLanguage = data.language;
                updateUIText();
                updateLanguageButtons();
            }
            
            // Update game duration if available
            if (data.game_duration_seconds !== undefined && data.game_start_timestamp !== undefined && data.game_start_timestamp > 0) {
                gameStartTime = parseInt(data.game_start_timestamp, 10);
                updateGameDurationDisplay();
                
                // Restart interval
                if (gameDurationInterval) {
                    clearInterval(gameDurationInterval);
                }
                gameDurationInterval = setInterval(updateGameDurationDisplay, 1000);
            }
            
            // Hide flag when starting new game
            document.getElementById('flag-display').style.display = 'none';
            // Ensure encrypted hint is visible
            document.getElementById('encrypted-hint-container').style.display = 'block';
            document.getElementById('pokemon-sprite').style.display = 'none';
            document.getElementById('pokemon-sprite').innerHTML = "";
            
            showMessage(data.message || t.newGameStarted, 'success');
            document.getElementById('guess-input').value = '';
            updateUI();
        } else {
            showMessage(t.errorStarting, 'error');
        }
    } catch (error) {
        showMessage(t.errorStarting, 'error');
        console.error('Error:', error);
    } finally {
        showLoading(false);
        document.getElementById('guess-input').focus();
    }
}

function updateUI() {
    // Update guesses remaining
    document.getElementById('guesses-remaining').textContent = gameState.guesses_remaining;
    
    // Update encrypted hint
    const encryptedHintEl = document.getElementById('encrypted-hint-text');
    if (gameState.encrypted_hint) {
        encryptedHintEl.textContent = gameState.encrypted_hint;
    } else {
        encryptedHintEl.textContent = '-';
    }
    
    // Update target pokemon (only show if game is over)
    const targetPokemonEl = document.getElementById('target-pokemon');
    if (gameState.game_over || gameState.game_won) {
        targetPokemonEl.style.display = 'block';
        document.getElementById('target-name').textContent = gameState.target_pokemon || 'Unknown';
        document.getElementById('encrypted-hint-container').style.display = 'none';
        document.getElementById('pokemon-sprite').style.display = 'block';
        if (gameState.pokemon_sprite) {
            showPokemonSprite(gameState.pokemon_sprite, gameState.target_pokemon);
        }
    } else {
        targetPokemonEl.style.display = 'none';
    }
    
    // Update guesses list
    const guessesList = document.getElementById('guesses-list');
    const guessesContainer = document.getElementById('guesses-container');
    
    if (gameState.guesses && gameState.guesses.length > 0) {
        guessesList.style.display = 'block';
        guessesContainer.innerHTML = gameState.guesses
            .map(guess => `<span class="guess-item">${escapeHtml(guess)}</span>`)
            .join('');
    } else {
        guessesList.style.display = 'none';
    }
    
    // Enable/disable form based on game state
    const guessInput = document.getElementById('guess-input');
    const guessBtn = document.getElementById('guess-btn');
    
    if (gameState.game_over || gameState.game_won) {
        guessInput.disabled = true;
        guessBtn.disabled = true;
    } else {
        guessInput.disabled = false;
        guessBtn.disabled = false;
    }
}

function showPokemonSprite(spriteUrl, pokemonName) {
    flagDiv = document.getElementById('pokemon-sprite');
    const spriteImg = document.createElement('img');
    spriteImg.src = spriteUrl;
    spriteImg.alt = `${pokemonName} image`;
    flagDiv.appendChild(spriteImg);
}

function showMessage(text, type) {
    const messageEl = document.getElementById('message');
    messageEl.textContent = text;
    messageEl.className = `message ${type} show`;
    
    // Auto-hide success messages after 5 seconds
    if (type === 'success') {
        setTimeout(() => {
            messageEl.classList.remove('show');
        }, 5000);
    }
}

function showLoading(show) {
    document.getElementById('loading').style.display = show ? 'block' : 'none';
}

function escapeHtml(text) {
    const div = document.createElement('div');
    div.textContent = text;
    return div.innerHTML;
}