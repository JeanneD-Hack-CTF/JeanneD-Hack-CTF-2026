// ============================================
// SPACE INVADERS - SIMPLE VERSION
// ============================================

// Wait for DOM to be ready
document.addEventListener('DOMContentLoaded', function() {
    const canvas = document.getElementById("gameCanvas");
    if (!canvas) {
        console.error("Canvas not found!");
        return;
    }

    const ctx = canvas.getContext("2d");

    // Game state
    let gameState = 'playing'; // Start directly
    let score = 0;
    let lives = 3;
    let level = 1;
    let frameCount = 0;

    // Player ship - simple square
    const player = {
        x: canvas.width / 2 - 25,
        y: canvas.height - 60,
        width: 50,
        height: 30,
        speed: 5,
        color: '#00ffff' // Cyan
    };

    // Bullets
    const bullets = [];
    const bulletSpeed = 8;

    // Enemies
    const enemies = [];
    const enemyRows = 5;
    const enemyCols = 10;
    const enemyWidth = 40;
    const enemyHeight = 30;
    const enemySpacing = 10;
    let enemyDirection = 1;
    let enemySpeed = 1;
    let enemyDropDistance = 20;

    // Initialize enemies with different colors
    function initEnemies() {
        enemies.length = 0;
        const startX = (canvas.width - (enemyCols * (enemyWidth + enemySpacing) - enemySpacing)) / 2;
        const startY = 80;
        
        // Different colors for each row
        const colors = ['#ff0000', '#ff8800', '#ffff00', '#00ff00', '#0088ff']; // Red, Orange, Yellow, Green, Blue
        
        for (let row = 0; row < enemyRows; row++) {
            for (let col = 0; col < enemyCols; col++) {
                enemies.push({
                    x: startX + col * (enemyWidth + enemySpacing),
                    y: startY + row * (enemyHeight + enemySpacing),
                    width: enemyWidth,
                    height: enemyHeight,
                    color: colors[row],
                    alive: true
                });
            }
        }
    }

    // Input handling
    const keys = {};
    document.addEventListener("keydown", (e) => {
        keys[e.key] = true;
        
        // Prevent default behavior for game keys to avoid page scrolling
        if (['ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown', ' ', 'Enter', 'p', 'P'].includes(e.key)) {
            e.preventDefault();
        }
        
        if (gameState === 'playing' && (e.key === 'p' || e.key === 'P')) {
            gameState = 'paused';
        }
        if (gameState === 'paused' && (e.key === 'p' || e.key === 'P')) {
            gameState = 'playing';
        }
        if (gameState === 'gameover' && e.key === 'Enter') {
            resetGame();
            gameState = 'playing';
            initEnemies();
        }
    });

    document.addEventListener("keyup", (e) => {
        keys[e.key] = false;
        // Prevent default for arrow keys on keyup too
        if (['ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown'].includes(e.key)) {
            e.preventDefault();
        }
    });

    // Draw functions
    function drawPlayer() {
        // Simple square for player
        ctx.fillStyle = player.color;
        ctx.fillRect(player.x, player.y, player.width, player.height);
    }

    function drawBullets() {
        // Simple yellow squares for bullets
        ctx.fillStyle = '#ffff00'; // Yellow
        for (let bullet of bullets) {
            ctx.fillRect(bullet.x, bullet.y, 4, 10);
        }
    }

    function drawEnemies() {
        // Simple colored squares for enemies
        for (let enemy of enemies) {
            if (!enemy.alive) continue;
            ctx.fillStyle = enemy.color;
            ctx.fillRect(enemy.x, enemy.y, enemy.width, enemy.height);
        }
    }

    function drawUI() {
        ctx.fillStyle = '#e8e8e8';
        ctx.font = '500 18px Inter, sans-serif';
        ctx.fillText(`SCORE: ${score}`, 20, 30);
        ctx.fillText(`LIVES: ${lives}`, 20, 60);
        ctx.fillText(`LEVEL: ${level}`, canvas.width - 150, 30);
    }

    function drawPaused() {
        ctx.fillStyle = 'rgba(0, 0, 0, 0.8)';
        ctx.fillRect(0, 0, canvas.width, canvas.height);
        
        ctx.fillStyle = '#ff6b9d';
        ctx.font = '600 36px Inter, sans-serif';
        ctx.textAlign = 'center';
        ctx.fillText('PAUSED', canvas.width / 2, canvas.height / 2);
        ctx.fillStyle = '#b0b0b0';
        ctx.font = '400 16px Inter, sans-serif';
        ctx.fillText('Press P to Resume', canvas.width / 2, canvas.height / 2 + 50);
        ctx.textAlign = 'left';
    }

    function drawGameOver() {
        ctx.fillStyle = 'rgba(0, 0, 0, 0.85)';
        ctx.fillRect(0, 0, canvas.width, canvas.height);
        
        ctx.fillStyle = '#ff6b6b';
        ctx.font = '700 42px Inter, sans-serif';
        ctx.textAlign = 'center';
        ctx.fillText('GAME OVER', canvas.width / 2, canvas.height / 2 - 50);
        
        ctx.fillStyle = '#6b73ff';
        ctx.font = '600 24px Inter, sans-serif';
        ctx.fillText(`Final Score: ${score}`, canvas.width / 2, canvas.height / 2 + 20);
        ctx.fillStyle = '#b0b0b0';
        ctx.font = '400 16px Inter, sans-serif';
        ctx.fillText('Press ENTER to Play Again', canvas.width / 2, canvas.height / 2 + 70);
        ctx.textAlign = 'left';
    }

    // Update functions
    function updatePlayer() {
        if (keys['ArrowLeft'] && player.x > 0) {
            player.x -= player.speed;
        }
        if (keys['ArrowRight'] && player.x < canvas.width - player.width) {
            player.x += player.speed;
        }
        
        // Shooting
        if (keys[' '] && frameCount % 10 === 0) {
            bullets.push({
                x: player.x + player.width / 2 - 2,
                y: player.y,
                width: 4,
                height: 10
            });
        }
    }

    function updateBullets() {
        for (let i = bullets.length - 1; i >= 0; i--) {
            bullets[i].y -= bulletSpeed;
            
            if (bullets[i].y < 0) {
                bullets.splice(i, 1);
            }
        }
    }

    function updateEnemies() {
        let shouldDrop = false;
        let maxX = 0;
        let minX = canvas.width;
        
        for (let enemy of enemies) {
            if (!enemy.alive) continue;
            if (enemy.x + enemy.width > maxX) maxX = enemy.x + enemy.width;
            if (enemy.x < minX) minX = enemy.x;
        }
        
        if (maxX >= canvas.width || minX <= 0) {
            shouldDrop = true;
            enemyDirection *= -1;
        }
        
        for (let enemy of enemies) {
            if (!enemy.alive) continue;
            enemy.x += enemySpeed * enemyDirection;
            if (shouldDrop) {
                enemy.y += enemyDropDistance;
            }
            
            // Check if enemies reached player
            if (enemy.y + enemy.height >= player.y) {
                gameState = 'gameover';
            }
        }
    }

    function checkCollisions() {
        // Bullets vs Enemies
        for (let i = bullets.length - 1; i >= 0; i--) {
            for (let j = enemies.length - 1; j >= 0; j--) {
                if (!enemies[j].alive) continue;
                
                const bullet = bullets[i];
                const enemy = enemies[j];
                
                if (bullet.x < enemy.x + enemy.width &&
                    bullet.x + bullet.width > enemy.x &&
                    bullet.y < enemy.y + enemy.height &&
                    bullet.y + bullet.height > enemy.y) {
                    
                    // Hit!
                    enemies[j].alive = false;
                    bullets.splice(i, 1);
                    score += 10;
                    break;
                }
            }
        }
        
        // Check if all enemies destroyed
        const aliveEnemies = enemies.filter(e => e.alive);
        if (aliveEnemies.length === 0) {
            level++;
            enemySpeed += 0.5;
            initEnemies();
        }
    }

    // Game functions
    function resetGame() {
        score = 0;
        lives = 3;
        level = 1;
        frameCount = 0;
        enemySpeed = 1;
        bullets.length = 0;
        player.x = canvas.width / 2 - 25;
    }

    // Main game loop
    function gameLoop() {
        frameCount++;
        
        // Clear canvas
        ctx.fillStyle = '#0f0f1a';
        ctx.fillRect(0, 0, canvas.width, canvas.height);
        
        if (gameState === 'playing') {
            updatePlayer();
            updateBullets();
            updateEnemies();
            checkCollisions();
            
            drawPlayer();
            drawBullets();
            drawEnemies();
            drawUI();
        } else if (gameState === 'paused') {
            drawPlayer();
            drawBullets();
            drawEnemies();
            drawUI();
            drawPaused();
        } else if (gameState === 'gameover') {
            drawPlayer();
            drawBullets();
            drawEnemies();
            drawUI();
            drawGameOver();
        }
        
        requestAnimationFrame(gameLoop);
    }

    // Make canvas focusable and focus it
    canvas.setAttribute('tabindex', '0');
    canvas.focus();

    // Keep focus on canvas when clicking
    canvas.addEventListener('click', () => {
        canvas.focus();
    });

    // Initialize - start game immediately
    console.log('Space Invaders initialized');
    console.log('Canvas size:', canvas.width, 'x', canvas.height);
    initEnemies();
    gameLoop();

    // Update score display if element exists
    setInterval(() => {
        const scoreElement = document.getElementById('score');
        if (scoreElement) {
            scoreElement.textContent = score;
        }
    }, 100);
});
