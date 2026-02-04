import { WSClient } from './wsClient.js';

const canvas = document.getElementById('gameCanvas');
const ctx = canvas.getContext('2d');

const tileSize = 32;
const map = {
  width: 0,
  height: 0,
  tiles: []
};

// Add camera object representing viewport offset
const camera = {
  x: 0,
  y: 0,
  width: canvas.width,
  height: canvas.height,
};

const keys = {};
window.addEventListener('keydown', e => { keys[e.code] = true });
window.addEventListener('keyup', e => { keys[e.code] = false });

const tilemap = [
  createTile("textures/Dirt.PNG"),
  createTile("textures/Grass.PNG"),
  createTile("textures/Stone.PNG"),
  createTile("textures/Wood.PNG"),
  createTile("textures/Leaves.PNG"),
  createTile("textures/wood.PNG"),
  createTile("textures/Sand.PNG"),
  createTile("textures/Coal.PNG"),
  createTile("textures/Gold.PNG"),
  createTile("textures/Diamond.PNG"),
  createTile("textures/Glass.PNG"),
];

// Inventory 
let selectedBlockType = 0; // default to ground

class Player {
  constructor(x, y) {
    this.x = x;
    this.y = y;
    this.width = tileSize * 0.9;
    this.height = tileSize * 1.7;
    this.vx = 0;
    this.vy = 0;
    this.speed = 3;
    this.jumpPower = 10;
    this.onGround = false;
    this.facingLeft = false;
    this.sprite = new Image();
    this.sprite.src = "textures/steve.PNG"
  }

  update(keys) {
    if (keys.ArrowLeft || keys.KeyA) {
      this.vx = -this.speed;
      this.facingLeft = true;
    } else if (keys.ArrowRight || keys.KeyD) {
      this.vx = this.speed;
      this.facingLeft = false;
    } else {
      this.vx = 0;
    }

    if (keys.Space && this.onGround) {
      this.vy = -this.jumpPower;
      this.onGround = false;
    }

    this.vy += 0.5; // gravity

    this.x += this.vx;
    if (this.collide()) {
      this.x -= this.vx;
    }

    this.y += this.vy;
    if (this.collide()) {
      if (this.vy > 0) this.onGround = true;
      this.y -= this.vy;
      this.vy = 0;
    } else {
      this.onGround = false;
    }
  }

  collide() {
    // Collision with map tiles
    const leftTile = Math.floor(this.x / tileSize);
    const rightTile = Math.floor((this.x + this.width) / tileSize);
    const topTile = Math.floor(this.y / tileSize);
    const bottomTile = Math.floor((this.y + this.height) / tileSize);

    for (let ty = topTile; ty <= bottomTile; ty++) {
      for (let tx = leftTile; tx <= rightTile; tx++) {
        if (ty >= 0 && ty < map.height && tx >= 0 && tx < map.width) {
          if (map.tiles[ty][tx] >= 0) return true;
        } else {
          return true; // Reach the border
        }
      }
    }
    return false;
  }

  draw(ctx) {
    ctx.save();
    if (!this.facingLeft) {
      // Flip horizontally around center of player
      ctx.translate(this.x + this.width / 2, this.y);
      ctx.scale(-1, 1);
      ctx.drawImage(this.sprite, -this.width / 2, 0, this.width, this.height);
    } else {
      ctx.drawImage(this.sprite, this.x, this.y, this.width, this.height);
    }
    ctx.restore();
  }
}

const player = new Player(0, 0);

// Prevent context menu on right click
canvas.addEventListener('contextmenu', e => e.preventDefault());

// Left click: destroy block
canvas.addEventListener('mousedown', (e) => {
  // Check if click on inventory bar
  const rect = canvas.getBoundingClientRect();
  const mouseX = e.clientX - rect.left;
  const mouseY = e.clientY - rect.top;

  const barWidth = 50 * tilemap.length;
  const barHeight = 50;
  const startX = (canvas.width - barWidth) / 2;
  const startY = 10;

  if (mouseY >= startY && mouseY <= startY + barHeight && mouseX >= startX && mouseX <= startX + barWidth) {
    const index = Math.floor((mouseX - startX) / 50);
    if (tilemap[index]) {
      selectedBlockType = index;
      return;  // Don't place/destroy block if clicked inventory bar
    }
  }

  if (e.button === 0) { // Left button
    const tile = getTileUnderMouse(e);
    if (tile) {
      const { tx, ty } = tile;
      map.tiles[ty][tx] = -1; // empty block
      window.ws.sendUpdateMap(tx, ty, -1).then(success => {
        if (success) {
          console.log("Update Map succeeded");
          map.tiles[ty][tx] = -1; // place a ground block (e.g., dirt)
        } else {
          console.log("Update Map failed or timeout");
        }
      });
    }
  } 
  if (e.button === 2) { // Right button
    const tile = getTileUnderMouse(e);
    if (tile) {
      const { tx, ty } = tile;
      // Place block only if empty and not inside player collision box
      if (map.tiles[ty][tx] === -1 && !playerOccupiesTile(tx, ty)) {
        window.ws.sendUpdateMap(tx, ty, selectedBlockType).then(success => {
          if (success) {
            console.log("Update Map succeeded");
            map.tiles[ty][tx] = selectedBlockType; // place a ground block (e.g., dirt)
          } else {
            console.log("Update Map failed or timeout");
          }
        });
      }
    }
  }
});

// Helper to get tile under mouse based on canvas coords and camera offset
function getTileUnderMouse(event) {
  const rect = canvas.getBoundingClientRect();
  const mouseX = event.clientX - rect.left + camera.x;
  const mouseY = event.clientY - rect.top + camera.y;

  const tx = Math.floor(mouseX / tileSize);
  const ty = Math.floor(mouseY / tileSize);

  if (tx >= 0 && tx < map.width && ty >= 0 && ty < map.height) {
    return { tx, ty };
  }
  return null;
}

// Helper to check if player occupies a given tile (to prevent placing a block inside player)
function playerOccupiesTile(tx, ty) {
  const playerLeftTile = Math.floor(player.x / tileSize);
  const playerRightTile = Math.floor((player.x + player.width) / tileSize);
  const playerTopTile = Math.floor(player.y / tileSize);
  const playerBottomTile = Math.floor((player.y + player.height) / tileSize);

  return (tx >= playerLeftTile && tx <= playerRightTile && ty >= playerTopTile && ty <= playerBottomTile);
}

function createTile(texture) {
  let img = new Image();
  img.src = texture;
  return img;
}

// Modify drawMap
function drawMap() {
  // Draw background first
  ctx.fillStyle = '#98d7ff'; 
  ctx.fillRect(camera.x, camera.y, camera.width, camera.height);
  for (let y = 0; y < map.height; y++) {
    for (let x = 0; x < map.width; x++) {
      const tile = map.tiles[y][x];
      if (0 <= tile && tile < tilemap.length) {
        ctx.drawImage(tilemap[tile], x * tileSize, y * tileSize, tileSize, tileSize);
        // Add stroke for tile edges if desired
        ctx.strokeStyle = '#000000';
        ctx.strokeRect(x * tileSize, y * tileSize, tileSize, tileSize);
      }
    }
  }
}

function drawInventory() {
  const barWidth = 50 * tilemap.length;
  const barHeight = 50;
  const startX = (canvas.width - barWidth) / 2;
  const startY = 10; // 10 pixels from top of canvas

  // Background bar
  ctx.fillStyle = 'rgba(0, 0, 0, 0.7)';
  ctx.fillRect(startX, startY, barWidth, barHeight);
  // display block options
  tilemap.forEach((block, index) => {
    const x = startX + index * 50;
    const y = startY;
    ctx.strokeStyle = 'white';
    ctx.strokeRect(x, y, 50, barHeight);    

    ctx.drawImage(block, x + 5, y + 5, 40, 40);
    if (index === selectedBlockType) {
      ctx.strokeStyle = 'yellow';
      ctx.lineWidth = 3;
      ctx.strokeRect(x + 2, y + 2, 46, 46);
      ctx.lineWidth = 1;
    }
  });
}

function gameLoop() {
  // Clear entire canvas before drawing
  ctx.clearRect(0, 0, canvas.width, canvas.height);

  // Update player first
  player.update(keys);

  // Calculate camera offset to center player
  camera.x = player.x + player.width / 2 - camera.width / 2;
  camera.y = player.y + player.height / 2 - camera.height / 2;

  // Clamp camera to map bounds so it doesn't show beyond map edges
  camera.x = Math.max(0, Math.min(camera.x, map.width * tileSize - camera.width));
  camera.y = Math.max(0, Math.min(camera.y, map.height * tileSize - camera.height));

  // Save current context state
  ctx.save();

  // Translate context inversely to camera position
  ctx.translate(-camera.x, -camera.y);

  // Draw map and player relative to camera
  drawMap();
  player.draw(ctx);

  // Restore context to original state
  ctx.restore();

  drawInventory();

  // Send player position to server if WebSocket connected
  // if (window.ws && window.ws.readyState === WebSocket.OPEN) {
  //   const data = { x: player.x, y: player.y };
  //   window.ws.send(JSON.stringify(data));
  // }

  requestAnimationFrame(gameLoop);
}

document.body.onload = function() {
  window.ws = new WSClient("ws://"+window.location.hostname+":8080", map);
  gameLoop();
};


