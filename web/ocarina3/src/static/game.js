// Game state
let ws, currentSequence = [], playerSequence = [], isPlaying = false, gameStarted = false, userKey = null, gameEnded = false;

const NOTES = ['A','B','D','E','F'];
const $id = (id) => document.getElementById(id);

// Utility functions
const getCookie = (name) => {
    const value = `; ${document.cookie}`;
    const parts = value.split(`; ${name}=`);
    return parts.length === 2 ? parts.pop().split(';').shift().replace(/^["']|["']$/g, '').trim() : null;
};

const updateTitleWithName = (name) => {
    const titleEl = $id('name-title');
    if (titleEl && name) titleEl.textContent = `${name}'s Ocarina`;
};

const showPopup = (popup) => {
    if (!popup) return;
    popup.classList.remove('hidden');
    popup.setAttribute('aria-hidden', 'false');
    const focusable = popup.querySelector('input, button, [tabindex]:not([tabindex="-1"])');
    if (focusable) setTimeout(() => focusable.focus(), 100);
};

const hidePopup = (popup) => {
    if (!popup) return;
    popup.classList.add('hidden');
    popup.setAttribute('aria-hidden', 'true');
};

const showInlineError = (containerId, message) => {
    const el = $id(containerId);
    if (el) {
        el.textContent = message;
        el.classList.add('visible');
    }
};

const clearInlineError = (containerId) => {
    const el = $id(containerId);
    if (el) {
        el.textContent = '';
        el.classList.remove('visible');
    }
};

const postJson = async (url, data) => {
    const res = await fetch(url, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(data)
    });
    if (!res.ok) throw new Error(`Request failed (${res.status})`);
    return res.json();
};

// Cache DOM elements
const els = {
    startButton: $id('start-button'),
    startScreen: $id('start-screen'),
    gameScreen: $id('game-screen'),
    hintButton: $id('hint-button'),
    hintPopup: $id('hint-popup'),
    hintClose: $id('hint-close'),
    keyPopup: $id('key-popup'),
    settingsButton: $id('settings-button'),
    settingsPopup: $id('settings-popup'),
    settingsSave: $id('settings-save'),
    settingsCancel: $id('settings-cancel'),
    playerNameInput: $id('player-name-input'),
    gameOverPopup: $id('game-over-popup'),
    popupMessage: $id('popup-message'),
    nameTitle: $id('name-title')
};

// Initialize player name from cookie
try {
    const playerName = getCookie('player_name');
    if (playerName) updateTitleWithName(playerName);
} catch (e) {
    console.warn('Could not read player_name cookie', e);
}

// Enable start button when ready
if (window.Preload) {
    Preload.onReady(() => {
        if (els.startButton) {
            els.startButton.disabled = false;
            els.startButton.textContent = 'Start';
        }
    });
} else {
    setTimeout(() => {
        if (els.startButton) {
            els.startButton.disabled = false;
            els.startButton.textContent = 'Start';
        }
    }, 1000);
}

// Initialize start button
if (els.startButton) {
    els.startButton.disabled = true;
    els.startButton.textContent = 'Loading...';
    els.startButton.addEventListener('click', () => {
        if (!gameStarted) showPopup(els.keyPopup);
    });
}

// Key popup handling
if (els.keyPopup) {
    const keySubmitBtn = $id('key-submit');
    const keyCancelBtn = $id('key-cancel');
    const keyInput = $id('key-input');

    if (keySubmitBtn && keyInput) {
        keySubmitBtn.addEventListener('click', () => {
            const key = keyInput.value.trim();
            if (!key) {
                showInlineError('key-error', 'Please enter a key.');
                keyInput.focus();
                return;
            }
            
            userKey = key;
            hidePopup(els.keyPopup);
            keyInput.value = '';
            clearInlineError('key-error');
            
            // Set the encryption key
            if (window.crypto) {
                crypto.setKey(userKey);
            }
            
            if (els.startScreen) els.startScreen.style.display = 'none';
            if (els.gameScreen) els.gameScreen.style.display = 'block';
            if (els.hintButton) els.hintButton.style.display = 'none';
            if (els.settingsButton) els.settingsButton.style.display = 'none';
            
            gameStarted = true;
            connect();
        });
        
        keyInput.addEventListener('keydown', (e) => {
            if (e.key === 'Enter') keySubmitBtn.click();
        });

        keyInput.addEventListener('input', () => clearInlineError('key-error'));
    }
    
    if (keyCancelBtn) {
        keyCancelBtn.addEventListener('click', () => {
            hidePopup(els.keyPopup);
            if (keyInput) keyInput.value = '';
            clearInlineError('key-error');
        });
    }
}

// Preload sounds
if (window.Preload) {
    Preload.preloadNotes(NOTES);
}

// WebSocket connection
function connect() {
    try {
        const protocol = window.location.protocol === 'https:' ? 'wss:' : 'ws:';
        ws = new WebSocket(`${protocol}//${window.location.host}/ws`);
        
        ws.onopen = () => {
            console.log("WebSocket connected, ready to play!");
        };
        
        ws.onmessage = (event) => {
            const data = JSON.parse(event.data);
            
            switch (data.type) {
                case "sequence":
                    processSequence(data);
                    break;
                case "result":
                    if (!data.data.correct) {
                        gameEnded = true;
                        showGameOverPopup("Wrong sequence!");
                    }
                    break;
                case "flag":
                    gameEnded = true;
                    showGameOverPopup(`🎉 ${data.data.message}\nFlag: ${data.data.flag}`);
                    break;
                case "gameover":
                case "timeout":
                    gameEnded = true;
                    showGameOverPopup(data.data.message);
                    break;
            }
        };

        ws.onerror = () => console.error("WebSocket error");
        ws.onclose = () => {
            if (gameStarted && !gameEnded) {
                showGameOverPopup("Connection lost!");
            }
        };
    } catch (e) {
        console.error("Error connecting to WebSocket:", e);
        showGameOverPopup("Failed to connect!");
    }
}

// Game functions
const sleep = (ms) => new Promise(resolve => setTimeout(resolve, ms));

const disableButtons = () => document.querySelectorAll('.note').forEach(b => b.disabled = true);
const enableButtons = () => document.querySelectorAll('.note').forEach(b => b.disabled = false);

async function processSequence(incoming) {
    if (!incoming) return;
    currentSequence = incoming.seq.split(',');
    updateRoundDisplay(incoming.round);
    playerSequence = [];
    isPlaying = false;
    disableButtons();
    
    await sleep(1500);
    await playSequence(currentSequence);
    isPlaying = true;
    enableButtons();
    playerSequence = [];
}

async function playSequence(seq) {
    const noteDuration = 800;
    const gap = 200;

    for (const note of seq) {
        const btn = document.querySelector(`.note[data-note="${note}"]`);
        if (btn) btn.classList.add('playing');
        
        const audio = window.Preload?.audioMap?.[note];
        if (audio) {
            audio.currentTime = 0;
            audio.play();
        }
        
        await sleep(noteDuration);
        if (btn) btn.classList.remove('playing');
        await sleep(gap);
    }
}

const updateRoundDisplay = (round) => {
    const display = $id("round-display");
    if (display) display.textContent = `Round ${round} / 99`;
};

const showGameOverPopup = (message) => {
    if (els.popupMessage) els.popupMessage.textContent = message;
    showPopup(els.gameOverPopup);
    
    if (els.hintButton) els.hintButton.style.display = 'inline-flex';
    if (els.settingsButton) els.settingsButton.style.display = 'inline-flex';
};

function playNote(note) {
    const audio = window.Preload?.audioMap?.[note];
    if (audio) {
        audio.currentTime = 0;
        audio.play();
    }

    if (!isPlaying) return;

    playerSequence.push(note);

    if (playerSequence.length === currentSequence.length) {
        isPlaying = false;
        disableButtons();
        
        // Encrypt sequence using crypto.js with user's key
        crypto.encrypt(playerSequence.join(','))
            .then(encryptedSequence => {
                if (ws && ws.readyState === WebSocket.OPEN) {
                    ws.send(JSON.stringify({sequence: encryptedSequence}));
                }
            })
            .catch(err => {
                console.error('Error encrypting sequence:', err);
                showGameOverPopup('Encryption error!');
            });
    }
}

// Add event listeners
document.querySelectorAll(".note").forEach(button => {
    button.addEventListener("click", () => playNote(button.dataset.note));
});

// Hint popup
if (els.hintButton && els.hintPopup) {
    els.hintButton.addEventListener('click', () => {
        // Play hint sound
        const hintAudio = window.Preload?.hintAudio;
        if (hintAudio) {
            hintAudio.currentTime = 0;
            hintAudio.play().catch(err => console.warn('Could not play hint sound:', err));
        }
        
        showPopup(els.hintPopup);
        els.hintButton.style.display = 'none';
        els.settingsButton.style.display = 'none';
    });
}

if (els.hintClose) {
    els.hintClose.addEventListener('click', () => {
        hidePopup(els.hintPopup);
        if (els.hintButton) els.hintButton.style.display = 'inline-flex';
        if (els.settingsButton) els.settingsButton.style.display = 'inline-flex';
    });
}

if (els.hintPopup) {
    els.hintPopup.addEventListener('click', (e) => {
        if (e.target === els.hintPopup) els.hintClose.click();
    });
}

// Settings popup
const getCurrentPlayerNameFromTitle = () => {
    const txt = els.nameTitle?.textContent || '';
    const match = txt.match(/^(.+?)'s\s+Ocarina/);
    return match ? match[1] : 'Jeanne';
};

if (els.settingsButton && els.settingsPopup) {
    els.settingsButton.addEventListener('click', () => {
        const currentName = getCurrentPlayerNameFromTitle();
        if (els.playerNameInput) els.playerNameInput.value = currentName;
        showPopup(els.settingsPopup);
        els.hintButton.style.display = 'none';
        els.settingsButton.style.display = 'none';
    });
}

if (els.settingsCancel) {
    els.settingsCancel.addEventListener('click', () => {
        hidePopup(els.settingsPopup);
        clearInlineError('settings-error');
        if (els.hintButton) els.hintButton.style.display = 'inline-flex';
        if (els.settingsButton) els.settingsButton.style.display = 'inline-flex';
    });
}

if (els.settingsSave && els.playerNameInput) {
    els.settingsSave.addEventListener('click', async () => {
        const newName = els.playerNameInput.value.trim();
        if (!newName) {
            showInlineError('settings-error', 'Name cannot be empty.');
            els.playerNameInput.focus();
            return;
        }

        try {
            await postJson('/set-name', {name: newName});
            updateTitleWithName(newName);
            hidePopup(els.settingsPopup);
            clearInlineError('settings-error');
            if (els.hintButton) els.hintButton.style.display = 'inline-flex';
            if (els.settingsButton) els.settingsButton.style.display = 'inline-flex';
        } catch (err) {
            showInlineError('settings-error', err.message || 'Failed to save name');
        }
    });
    
    els.playerNameInput.addEventListener('keydown', (e) => {
        if (e.key === 'Enter') els.settingsSave.click();
    });
}

if (els.settingsPopup) {
    els.settingsPopup.addEventListener('click', (e) => {
        if (e.target === els.settingsPopup) els.settingsCancel.click();
    });
}