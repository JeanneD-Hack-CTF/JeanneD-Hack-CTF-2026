// ============================================
// SNAKE GAME - SIMPLE VERSION
// ============================================

// Wait for DOM to be ready
document.addEventListener('DOMContentLoaded', function() {
    const canvas = document.getElementById("snake-canvas");
    if (!canvas) {
        console.error("Canvas not found!");
        return;
    }

    const ctx = canvas.getContext("2d");

    // Game configuration
    const box = 20;
    const rows = Math.floor(canvas.height / box);
    const cols = Math.floor(canvas.width / box);

    // Game state
    let gameState = 'playing'; // Start directly
    let score = 0;
    let highScore = localStorage.getItem('snakeHighScore') || 0;
    let gameSpeed = 150;

    // Spawn food at random location
    function spawnFood() {
        let newFood;
        do {
            newFood = {
                x: Math.floor(Math.random() * cols) * box,
                y: Math.floor(Math.random() * rows) * box
            };
        } while (snake.some(segment => segment.x === newFood.x && segment.y === newFood.y));
        
        return newFood;
    }

    // Snake - start with simple green squares
    let snake = [{ x: Math.floor(cols / 2) * box, y: Math.floor(rows / 2) * box }];
    let direction = "RIGHT";
    let nextDirection = "RIGHT";

    // Food - simple red square
    let food = spawnFood();

    // Input handling
    document.addEventListener("keydown", (e) => {
        // Prevent default behavior for arrow keys and game keys
        if (['ArrowLeft', 'ArrowUp', 'ArrowRight', 'ArrowDown', 'Enter', 'p', 'P'].includes(e.key)) {
            e.preventDefault();
        }

        if (gameState === 'playing') {
            switch (e.key) {
                case "ArrowLeft":
                    if (direction !== "RIGHT") nextDirection = "LEFT";
                    break;
                case "ArrowUp":
                    if (direction !== "DOWN") nextDirection = "UP";
                    break;
                case "ArrowRight":
                    if (direction !== "LEFT") nextDirection = "RIGHT";
                    break;
                case "ArrowDown":
                    if (direction !== "UP") nextDirection = "DOWN";
                    break;
                case "p":
                case "P":
                    gameState = 'paused';
                    break;
            }
        } else if (gameState === 'paused') {
            if (e.key === 'p' || e.key === 'P') {
                gameState = 'playing';
            }
        } else if (gameState === 'gameover') {
            if (e.key === 'Enter') {
                resetGame();
                gameState = 'playing';
            }
        }
    });

    // Draw functions
    function drawSnake() {
        // Draw snake as green squares
        ctx.fillStyle = '#00ff00'; // Green
        snake.forEach((segment) => {
            ctx.fillRect(segment.x, segment.y, box, box);
        });
    }

    function drawFood() {
        // Draw food as red square
        ctx.fillStyle = '#ff0000'; // Red
        ctx.fillRect(food.x, food.y, box, box);
    }

    function drawUI() {
        ctx.fillStyle = '#e8e8e8';
        ctx.font = '500 16px Inter, sans-serif';
        ctx.fillText(`SCORE: ${score}`, 10, 25);
        ctx.fillText(`HIGH: ${highScore}`, 10, 50);
    }

    function drawPaused() {
        ctx.fillStyle = 'rgba(0, 0, 0, 0.7)';
        ctx.fillRect(0, 0, canvas.width, canvas.height);
        
        ctx.fillStyle = '#ff6b9d';
        ctx.font = '600 32px Inter, sans-serif';
        ctx.textAlign = 'center';
        ctx.fillText('PAUSED', canvas.width / 2, canvas.height / 2);
        ctx.fillStyle = '#b0b0b0';
        ctx.font = '400 14px Inter, sans-serif';
        ctx.fillText('Press P to Resume', canvas.width / 2, canvas.height / 2 + 40);
        ctx.textAlign = 'left';
    }

    function drawGameOver() {
        ctx.fillStyle = 'rgba(0, 0, 0, 0.85)';
        ctx.fillRect(0, 0, canvas.width, canvas.height);
        
        ctx.fillStyle = '#ff6b6b';
        ctx.font = '700 36px Inter, sans-serif';
        ctx.textAlign = 'center';
        ctx.fillText('GAME OVER', canvas.width / 2, canvas.height / 2 - 60);
        
        ctx.fillStyle = '#6b73ff';
        ctx.font = '600 20px Inter, sans-serif';
        ctx.fillText(`Score: ${score}`, canvas.width / 2, canvas.height / 2 - 10);
        
        if (score > highScore) {
            ctx.fillStyle = '#4ecdc4';
            ctx.fillText('NEW HIGH SCORE!', canvas.width / 2, canvas.height / 2 + 30);
        }
        
        ctx.fillStyle = '#b0b0b0';
        ctx.font = '400 14px Inter, sans-serif';
        ctx.fillText('Press ENTER to Play Again', canvas.width / 2, canvas.height / 2 + 70);
        ctx.textAlign = 'left';
    }

    // Update functions
    function move() {
        direction = nextDirection;
        
        let head = { ...snake[0] };
        
        switch (direction) {
            case "LEFT": head.x -= box; break;
            case "RIGHT": head.x += box; break;
            case "UP": head.y -= box; break;
            case "DOWN": head.y += box; break;
        }
        
        // Check wall collision
        if (head.x < 0 || head.x >= canvas.width || head.y < 0 || head.y >= canvas.height) {
            gameOver();
            return;
        }
        
        // Check self collision
        if (snake.some(segment => segment.x === head.x && segment.y === head.y)) {
            gameOver();
            return;
        }
        
        snake.unshift(head);
        
        // Check food collision
        if (head.x === food.x && head.y === food.y) {
            score += 10;
            food = spawnFood();
            
            // Increase speed slightly
            if (gameSpeed > 80) {
                gameSpeed -= 2;
            }
            
            // Update high score
            if (score > highScore) {
                highScore = score;
                localStorage.setItem('snakeHighScore', highScore);
            }
        } else {
            snake.pop();
        }
    }

    function gameOver() {
        gameState = 'gameover';
    }

    function resetGame() {
        score = 0;
        gameSpeed = 150;
        snake = [{ x: Math.floor(cols / 2) * box, y: Math.floor(rows / 2) * box }];
        direction = "RIGHT";
        nextDirection = "RIGHT";
        food = spawnFood();
    }

    // Main game loop
    function gameLoop() {
        // Clear canvas
        ctx.fillStyle = '#0f0f1a';
        ctx.fillRect(0, 0, canvas.width, canvas.height);
        
        if (gameState === 'playing') {
            move();
            drawFood();
            drawSnake();
            drawUI();
        } else if (gameState === 'paused') {
            drawFood();
            drawSnake();
            drawUI();
            drawPaused();
        } else if (gameState === 'gameover') {
            drawFood();
            drawSnake();
            drawUI();
            drawGameOver();
        }
        
        setTimeout(() => {
            requestAnimationFrame(gameLoop);
        }, gameState === 'playing' ? gameSpeed : 100);
    }

    // Make canvas focusable and focus it
    canvas.setAttribute('tabindex', '0');
    canvas.focus();
    
    // Keep focus on canvas when clicking
    canvas.addEventListener('click', () => {
        canvas.focus();
    });

    // Initialize - start game immediately
    console.log('Snake game initialized');
    console.log('Canvas size:', canvas.width, 'x', canvas.height);
    console.log('Snake starting position:', snake[0]);
    gameLoop();

    // Update score display if element exists
    setInterval(() => {
        const scoreElement = document.getElementById('score');
        if (scoreElement) {
            scoreElement.textContent = score;
        }
    }, 100);
});
