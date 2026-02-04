<?php 
$isGamePage = true;
require_once __DIR__ . '/header.php'; 
?>
<?php
// Mini RPG au tour par tour (session-based)

if (!isset($_SESSION['rpg'])) {
    $_SESSION['rpg'] = [
        'player' => [
            'name' => isLoggedIn() ? currentUser() : 'Héros',
            'hp' => 30,
            'hpMax' => 30,
            'atkMin' => 4,
            'atkMax' => 8,
            'potions' => 2,
            'level' => 1,
            'xp' => 0,
            'skillPoints' => 0,
            'spells' => [
                'fireball' => ['level' => 1, 'cd' => 0],
                'shield' => ['level' => 1, 'cd' => 0],
                'ice' => ['level' => 1, 'cd' => 0],
            ],
            'shieldActive' => 0,
        ],
        'enemy' => null,
        'depth' => 1,
        'level' => 1,
        'killsInLevel' => 0,
        'needBoss' => 0,
        'sessionKills' => 0,
        'log' => [],
        'state' => 'menu' // menu | play | runs
    ];
}

$ENEMIES = [
    ['name' => 'Orc', 'emoji' => '🧌', 'hp' => 18, 'atkMin' => 3, 'atkMax' => 6],
    ['name' => 'Troll', 'emoji' => '👹', 'hp' => 22, 'atkMin' => 2, 'atkMax' => 7],
    ['name' => 'Gobelin', 'emoji' => '👺', 'hp' => 14, 'atkMin' => 2, 'atkMax' => 5],
    ['name' => 'Nain enragé', 'emoji' => '🧔‍♂️', 'hp' => 20, 'atkMin' => 4, 'atkMax' => 6],
    ['name' => 'Dragonnet', 'emoji' => '🐉', 'hp' => 26, 'atkMin' => 3, 'atkMax' => 8],
];

$CLASSES = [
    'elfe' => [ 'label' => 'Elfe 🧝', 'hpMax' => 28, 'atkMin' => 3, 'atkMax' => 7, 'potions' => 3, 'spells' => ['fireball'=>1,'shield'=>2,'ice'=>2] ],
    'guerrier' => [ 'label' => 'Guerrier ⚔️', 'hpMax' => 40, 'atkMin' => 5, 'atkMax' => 9, 'potions' => 2, 'spells' => ['fireball'=>1,'shield'=>2,'ice'=>1] ],
    'mage' => [ 'label' => 'Mage 🔮', 'hpMax' => 26, 'atkMin' => 2, 'atkMax' => 6, 'potions' => 3, 'spells' => ['fireball'=>2,'shield'=>1,'ice'=>2] ],
    'archer' => [ 'label' => 'Archer 🏹', 'hpMax' => 30, 'atkMin' => 4, 'atkMax' => 8, 'potions' => 2, 'spells' => ['fireball'=>1,'shield'=>1,'ice'=>2] ],
];

$BOSSES = [
    ['name' => 'Chef Orc', 'emoji' => '🧌👑', 'hp' => 40, 'atkMin' => 5, 'atkMax' => 10],
    ['name' => 'Seigneur Troll', 'emoji' => '👹👑', 'hp' => 55, 'atkMin' => 6, 'atkMax' => 11],
    ['name' => 'Wyrm Ancien', 'emoji' => '🐲', 'hp' => 70, 'atkMin' => 7, 'atkMax' => 12],
];

function rpgPushLog($msg) {
    $_SESSION['rpg']['log'][] = $msg;
    if (count($_SESSION['rpg']['log']) > 8) {
        $_SESSION['rpg']['log'] = array_slice($_SESSION['rpg']['log'], -8);
    }
}

function scaleEnemy($unit, $mult) {
    $unit['hp'] = (int)round($unit['hp'] * $mult);
    $unit['atkMin'] = (int)max(1, round($unit['atkMin'] * $mult));
    $unit['atkMax'] = (int)max($unit['atkMin'] + 1, round($unit['atkMax'] * $mult));
    return $unit;
}

function isBossPending() { return (int)($_SESSION['rpg']['needBoss'] ?? 0) === 1; }

function ensureEnemy($ENEMIES) {
    if (!$_SESSION['rpg']['enemy']) {
        // Heal player at the start of each new combat
        $_SESSION['rpg']['player']['hp'] = $_SESSION['rpg']['player']['hpMax'];
        $level = $_SESSION['rpg']['level'];
        $mult = 1 + ($level - 1) * 0.35;
        if (isBossPending()) { global $BOSSES; $e = $BOSSES[($level - 1) % count($BOSSES)]; $isBoss = true; } else { $e = $ENEMIES[array_rand($ENEMIES)]; $isBoss = false; }
        $e = scaleEnemy($e, $mult);
        $_SESSION['rpg']['enemy'] = [
            'name' => $e['name'],
            'emoji' => $e['emoji'],
            'hp' => $e['hp'],
            'hpMax' => $e['hp'],
            'atkMin' => $e['atkMin'],
            'atkMax' => $e['atkMax'],
            'isBoss' => $isBoss,
        ];
        rpgPushLog(($isBoss ? '👑 Boss ' : 'Un ') . $e['name'] . ' ' . $e['emoji'] . ' surgit (Niveau ' . $level . ') !');
    }
}

// Handlers menu / navigation
if (($_POST['action'] ?? '') === 'menu') {
    $_SESSION['rpg']['state'] = 'menu';
}
if (($_POST['action'] ?? '') === 'show') {
    $_SESSION['rpg']['state'] = 'runs';
}
// Proceed to next enemy within the same run (after a kill)
if (($_POST['action'] ?? '') === 'next' && ($_SESSION['rpg']['state'] ?? '') === 'play') {
    $_SESSION['rpg']['enemy'] = null;
}

if (($_POST['action'] ?? '') === 'new' || ($_POST['action'] ?? '') === 'start') {
    // New game -> go to class selection first
    $_SESSION['rpg'] = [
        'player' => [ 'name' => isLoggedIn() ? currentUser() : 'Héros' ],
        'enemy' => null,
        'depth' => 1,
        'level' => 1,
        'killsInLevel' => 0,
        'needBoss' => 0,
        'sessionKills' => 0,
        'log' => [],
        'state' => 'class'
    ];
}

if (($_POST['action'] ?? '') === 'pick_class' && isset($_POST['cls'])) {
    $cls = $_POST['cls'];
    global $CLASSES;
    if (isset($CLASSES[$cls])) {
        $preset = $CLASSES[$cls];
        $_SESSION['rpg']['player'] = [
            'name' => isLoggedIn() ? currentUser() : 'Héros',
            'class' => $cls,
            'classLabel' => $preset['label'],
            'hp' => $preset['hpMax'],
            'hpMax' => $preset['hpMax'],
            'atkMin' => $preset['atkMin'],
            'atkMax' => $preset['atkMax'],
            'potions' => $preset['potions'],
            'level' => 1,
            'xp' => 0,
            'skillPoints' => 0,
            'spells' => [
                'fireball' => ['level' => $preset['spells']['fireball'], 'cd' => 0],
                'shield' => ['level' => $preset['spells']['shield'], 'cd' => 0],
                'ice' => ['level' => $preset['spells']['ice'], 'cd' => 0],
            ],
            'shieldActive' => 0,
        ];
        $_SESSION['rpg']['state'] = 'play';
    }
}

ensureEnemy($ENEMIES);

$p =& $_SESSION['rpg']['player'];
$e =& $_SESSION['rpg']['enemy'];

function gainXpAndMaybeLevel(&$p, $amount) {
    $p['xp'] += $amount;
    while ($p['xp'] >= 10 + ($p['level'] - 1) * 5) {
        $p['xp'] -= 10 + ($p['level'] - 1) * 5;
        $p['level'] += 1;
        $p['hpMax'] += 4;
        $p['hp'] = $p['hpMax'];
        $p['atkMin'] += 1;
        $p['atkMax'] += 1;
        $p['potions'] += 1;
        $p['skillPoints'] += 1;
        rpgPushLog('⬆️ Niveau ' . $p['level'] . ' atteint ! PV max +4, attaque +1, potion +1, +1 point.');
    }
}

function spellReady($p, $key) { return ($p['spells'][$key]['cd'] ?? 0) <= 0; }

function useSpell(&$p, &$e, $action) {
    if ($action === 'fireball' && spellReady($p, 'fireball')) {
        $lvl = $p['spells']['fireball']['level'];
        $dmg = 6 + 2 * $lvl + rand(0, 3);
        $e['hp'] = max(0, $e['hp'] - $dmg);
        $p['spells']['fireball']['cd'] = max(2, 4 - (int)floor($lvl / 2));
        rpgPushLog('🔥 Boule de feu inflige ' . $dmg . ' PV !');
        return true;
    }
    if ($action === 'shield' && spellReady($p, 'shield')) {
        $lvl = $p['spells']['shield']['level'];
        $p['shieldActive'] = 1 + (int)floor($lvl / 2);
        $p['spells']['shield']['cd'] = 4;
        rpgPushLog('🛡️ Bouclier magique activé !');
        return true;
    }
    if ($action === 'ice' && spellReady($p, 'ice')) {
        $lvl = $p['spells']['ice']['level'];
        $dmg = 4 + $lvl + rand(0, 2);
        $e['hp'] = max(0, $e['hp'] - $dmg);
        $p['spells']['ice']['cd'] = 3;
        rpgPushLog('❄️ Éclair de glace inflige ' . $dmg . ' PV !');
        return true;
    }
    rpgPushLog('✨ Le sort n’est pas prêt.');
    return false;
}

function tickCooldowns(&$p) {
    foreach ($p['spells'] as $k => $s) {
        if ($p['spells'][$k]['cd'] > 0) { $p['spells'][$k]['cd'] -= 1; }
    }
}

if ($_SESSION['rpg']['state'] === 'play' && ($p['hp'] > 0) && ($e['hp'] > 0)) {
    $action = $_POST['action'] ?? '';
    if ($action === 'attack') {
        $dmg = rand($p['atkMin'], $p['atkMax']);
        $e['hp'] = max(0, $e['hp'] - $dmg);
        rpgPushLog('🗡️ ' . $p['name'] . ' frappe pour ' . $dmg . ' PV.');
    } elseif ($action === 'heal') {
        if ($p['potions'] > 0) {
            $heal = rand(6, 10);
            $p['hp'] = min($p['hpMax'], $p['hp'] + $heal);
            $p['potions'] -= 1;
            rpgPushLog('🧪 ' . $p['name'] . ' boit une potion et récupère ' . $heal . ' PV.');
        } else {
            rpgPushLog('🧪 Plus de potions !');
        }
    } elseif (in_array($action, ['fireball','shield','ice'], true)) {
        useSpell($p, $e, $action);
    } elseif ($action === 'up_fireball' && $p['skillPoints'] > 0) {
        $p['spells']['fireball']['level'] += 1; $p['skillPoints'] -= 1; rpgPushLog('🔥 Boule de feu améliorée !');
    } elseif ($action === 'up_shield' && $p['skillPoints'] > 0) {
        $p['spells']['shield']['level'] += 1; $p['skillPoints'] -= 1; rpgPushLog('🛡️ Bouclier amélioré !');
    } elseif ($action === 'up_ice' && $p['skillPoints'] > 0) {
        $p['spells']['ice']['level'] += 1; $p['skillPoints'] -= 1; rpgPushLog('❄️ Glace améliorée !');
    }

    if ($e['hp'] > 0 && ($action === 'attack' || $action === 'heal' || in_array($action, ['fireball','shield','ice'], true))) {
        $edmg = rand($e['atkMin'], $e['atkMax']);
        if ($p['shieldActive'] > 0) {
            $reduced = max(0, $edmg - 3);
            $p['hp'] = max(0, $p['hp'] - $reduced);
            $p['shieldActive'] -= 1;
            rpgPushLog('🛡️ Bouclier réduit les dégâts à ' . $reduced . ' PV.');
        } else {
            $p['hp'] = max(0, $p['hp'] - $edmg);
        }
        rpgPushLog($e['emoji'] . ' ' . $e['name'] . ' riposte pour ' . $edmg . ' PV !');
        tickCooldowns($p);
    }
}

if ($_SESSION['rpg']['state'] === 'play' && $e['hp'] <= 0) {
    rpgPushLog('🏆 ' . $e['name'] . ' est vaincu !');
    gainXpAndMaybeLevel($p, isBossPending() ? 8 : 4);
    // Persist progress for logged-in users
    if (isLoggedIn()) {
        $username = currentUser();
        $users = loadUsers();
        if (!isset($users[$username])) { $users[$username] = ['password' => '', 'avatar' => '']; }
        if (!isset($users[$username]['rpg'])) { $users[$username]['rpg'] = ['level'=>1,'xp'=>0,'depth'=>1,'kills'=>0]; }
        $users[$username]['rpg']['level'] = $p['level'];
        $users[$username]['rpg']['xp'] = $p['xp'];
        $users[$username]['rpg']['depth'] = $_SESSION['rpg']['depth'];
        $users[$username]['rpg']['kills'] = ($users[$username]['rpg']['kills'] ?? 0) + 1;
        $users[$username]['rpg']['class'] = $p['class'] ?? null;
        $users[$username]['rpg']['classLabel'] = $p['classLabel'] ?? null;
        // optional: partial score update mid-run (not archived yet)
        saveUsers($users);
    }
    $_SESSION['rpg']['sessionKills'] += 1;
    if (isBossPending()) {
        // boss down -> next level
        $_SESSION['rpg']['level'] += 1;
        $_SESSION['rpg']['killsInLevel'] = 0;
        $_SESSION['rpg']['needBoss'] = 0;
        rpgPushLog('⛳ Passage au niveau ' . $_SESSION['rpg']['level'] . ' !');
    } else {
        $_SESSION['rpg']['killsInLevel'] += 1;
        if ($_SESSION['rpg']['killsInLevel'] >= 5) {
            $_SESSION['rpg']['needBoss'] = 1;
            rpgPushLog('⚠️ Un Boss approche…');
        }
    }
    $_SESSION['rpg']['enemy'] = null;
}
if ($_SESSION['rpg']['state'] === 'play' && $p['hp'] <= 0) {
    rpgPushLog('💀 ' . $p['name'] . ' s’écroule…');
    // Archive finished run (death) if logged-in
    if (isLoggedIn()) {
        $username = currentUser();
        $users = loadUsers();
        if (!isset($users[$username])) { $users[$username] = ['password' => '', 'avatar' => '']; }
        if (!isset($users[$username]['runs'])) { $users[$username]['runs'] = []; }
        $score = $p['level'] * 10 + ($_SESSION['rpg']['depth'] - 1) * 3 + ($users[$username]['rpg']['kills'] ?? 0) * 2;
        $users[$username]['runs'][] = [
            'at' => time(),
            'level' => $p['level'],
            'xp' => $p['xp'],
            'depth' => $_SESSION['rpg']['depth'] - 1,
            'score' => $score,
            'class' => $p['class'] ?? null,
            'classLabel' => $p['classLabel'] ?? null
        ];
        saveUsers($users);
    }
    $_SESSION['rpg']['state'] = 'menu';
}
?>
<h1 style="text-align: center; margin-bottom: 30px;">🗡️ Le Jeu</h1>
<?php if ($_SESSION['rpg']['state'] === 'play'): ?>
<div class="hud">
    <div class="tag">Score: <strong><?php echo ($p['level'] * 10) + ($_SESSION['rpg']['level'] - 1) * 15 + ($_SESSION['rpg']['sessionKills'] * 2); ?></strong></div>
    <div class="tag">Niveau: <strong><?php echo $_SESSION['rpg']['level']; ?></strong> <?php echo isBossPending() ? '<span class="boss">(Boss 👑)</span>' : '(x'.max(0,5 - ($_SESSION['rpg']['killsInLevel'] ?? 0)).' mobs)'; ?></div>
    <div class="tag">XP: <strong><?php echo $p['xp']; ?></strong> | Points: <strong><?php echo $p['skillPoints']; ?></strong></div>
</div>
<?php endif; ?>
<?php if ($_SESSION['rpg']['state'] === 'menu'): ?>
    <div class="game-menu">
        <p>Bienvenue dans le donjon. Que souhaitez-vous faire ?</p>
        <form method="post" style="display:flex;gap:10px;justify-content:center;">
            <button class="btn btn-primary" type="submit" name="action" value="start">🎮 New Game</button>
            <button class="btn btn-secondary" type="submit" name="action" value="show">📜 Show Games</button>
        </form>
    </div>
<?php elseif ($_SESSION['rpg']['state'] === 'class'): ?>
    <div class="game-menu">
        <h2>Choisissez votre classe</h2>
        <form method="post" style="display:flex;gap:10px;flex-wrap:wrap;justify-content:center;">
            <input type="hidden" name="action" value="pick_class">
            <button class="btn btn-primary" name="cls" value="guerrier">Guerrier ⚔️</button>
            <button class="btn btn-secondary" name="cls" value="elfe">Elfe 🧝</button>
            <button class="btn btn-secondary" name="cls" value="mage">Mage 🔮</button>
            <button class="btn btn-secondary" name="cls" value="archer">Archer 🏹</button>
        </form>
    </div>
<?php elseif ($_SESSION['rpg']['state'] === 'runs'): ?>
    <div class="game-menu">
        <h2>📜 Parties précédentes</h2>
        <?php
        $runsRows = [];
        if (isLoggedIn()) {
            $u = currentUser();
            $all = loadUsers();
            $runsRows = $all[$u]['runs'] ?? [];
            usort($runsRows, function($a,$b){ return ($b['score'] ?? 0) <=> ($a['score'] ?? 0); });
        }
        ?>
        <?php if (!isLoggedIn()): ?>
            <p>Connectez-vous pour voir vos parties.</p>
        <?php elseif (!$runsRows): ?>
            <p>Aucune partie archivée pour l'instant.</p>
        <?php else: ?>
        <table style="width:100%;text-align:left;border-collapse:collapse;">
            <thead>
                <tr>
                    <th style="padding:6px;border-bottom:2px solid #2ca39a;">Date</th>
                    <th style="padding:6px;border-bottom:2px solid #2ca39a;">Niveau</th>
                    <th style="padding:6px;border-bottom:2px solid #2ca39a;">XP</th>
                    <th style="padding:6px;border-bottom:2px solid #2ca39a;">Profondeur</th>
                    <th style="padding:6px;border-bottom:2px solid #2ca39a;">Score</th>
                </tr>
            </thead>
            <tbody>
                <?php foreach ($runsRows as $rr): ?>
                <tr>
                    <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo date('Y-m-d H:i', $rr['at']); ?></td>
                    <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo (int)$rr['level']; ?></td>
                    <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo (int)$rr['xp']; ?></td>
                    <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo (int)$rr['depth']; ?></td>
                    <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo (int)$rr['score']; ?></td>
                </tr>
                <?php endforeach; ?>
            </tbody>
        </table>
        <?php endif; ?>
        <form method="post" style="margin-top:12px;">
            <button type="submit" name="action" value="menu">⬅️ Retour</button>
        </form>
    </div>
<?php else: ?>

<div class="game-wrapper">
    <div class="panel stats">
        <h2 class="panel-title">🧝 Héros</h2>
        <div style="font-size: 2.5rem; margin: 12px 0;">🧝</div>
        <p style="font-size: 1.2rem; margin-bottom: 15px; font-weight: 600;"><strong><?php echo h($p['name']); ?></strong></p>
        <div style="margin: 15px 0;">
            <div style="display: flex; justify-content: space-between; margin-bottom: 8px; font-size: 0.9rem;">
                <span>Points de Vie</span>
                <span><strong><?php echo $p['hp']; ?></strong> / <?php echo $p['hpMax']; ?></span>
            </div>
            <div class="hp-bar">
                <div class="hp-bar-fill" style="width: <?php echo ($p['hp'] / $p['hpMax']) * 100; ?>%;">
                    <span class="hp-bar-text"><?php echo $p['hp']; ?> / <?php echo $p['hpMax']; ?></span>
                </div>
            </div>
        </div>
        <div style="margin-top: 15px; padding-top: 12px; border-top: 1px solid rgba(255,255,255,0.1);">
            <p style="margin: 8px 0; font-size: 0.95rem;">🧪 Potions: <strong><?php echo $p['potions']; ?></strong></p>
            <p style="margin: 8px 0; font-size: 0.95rem;">⭐ Niveau: <strong><?php echo $p['level']; ?></strong> | XP: <strong><?php echo $p['xp']; ?></strong></p>
            <p style="margin: 8px 0; font-size: 0.95rem;">✨ Points: <strong><?php echo $p['skillPoints']; ?></strong></p>
            <?php if (isset($p['classLabel'])): ?>
                <p style="margin-top: 12px; padding-top: 10px; border-top: 1px solid rgba(255,255,255,0.1); font-size: 0.95rem;">
                    Classe: <strong><?php echo h($p['classLabel']); ?></strong>
                </p>
            <?php endif; ?>
        </div>
    </div>
    <div class="panel enemy">
        <h2 class="panel-title"><?php echo $e['isBoss'] ? '👑 Boss' : 'Ennemi'; ?></h2>
        <div class="combat-emoji"><?php echo $e['emoji']; ?></div>
        <div class="enemy-name <?php echo $e['isBoss'] ? 'boss' : ''; ?>"><?php echo h($e['name']); ?></div>
        <p style="margin-bottom: 12px; color: #b0b0b0; font-size: 0.9rem;">Niveau <?php echo $_SESSION['rpg']['depth']; ?></p>
        <div style="margin: 15px 0;">
            <div style="display: flex; justify-content: space-between; margin-bottom: 8px; font-size: 0.9rem;">
                <span>Points de Vie</span>
                <span><strong><?php echo $e['hp']; ?></strong> / <?php echo $e['hpMax']; ?></span>
            </div>
            <div class="hp-bar">
                <div class="hp-bar-fill enemy" style="width: <?php echo ($e['hp'] / $e['hpMax']) * 100; ?>%;">
                    <span class="hp-bar-text"><?php echo $e['hp']; ?> / <?php echo $e['hpMax']; ?></span>
                </div>
            </div>
        </div>
        <div style="margin-top: 15px; padding-top: 12px; border-top: 1px solid rgba(255,255,255,0.1);">
            <p style="margin: 8px 0; font-size: 0.95rem;">
                Attaque: <strong><?php echo $e['atkMin']; ?>-<?php echo $e['atkMax']; ?></strong>
            </p>
        </div>
    </div>

    <form method="post" class="actions">
        <input type="hidden" name="csrf" value="1">
        <button type="submit" name="action" value="attack" style="background: linear-gradient(135deg, #ff6b6b, #ff5252);">🗡️ Attaquer</button>
        <button type="submit" name="action" value="heal" style="background: linear-gradient(135deg, #81c784, #66bb6a);">🧪 Soigner</button>
        <button type="submit" name="action" value="fireball" <?php if ($p['spells']['fireball']['cd'] > 0) echo 'disabled style="opacity: 0.5; cursor: not-allowed;"'; ?>>🔥 Boule de feu</button>
        <button type="submit" name="action" value="shield" <?php if ($p['spells']['shield']['cd'] > 0) echo 'disabled style="opacity: 0.5; cursor: not-allowed;"'; ?>>🛡️ Bouclier</button>
        <button type="submit" name="action" value="ice" <?php if ($p['spells']['ice']['cd'] > 0) echo 'disabled style="opacity: 0.5; cursor: not-allowed;"'; ?>>❄️ Glace</button>
        <?php if ($e['hp'] <= 0): ?>
            <button type="submit" name="action" value="next" style="background: linear-gradient(135deg, #ffb703, #ffa000); grid-column: 1 / -1; max-width: 100%;">➡️ Combat suivant</button>
        <?php endif; ?>
    </form>

    <div class="panel skills">
        <h2 class="panel-title">✨ Compétences & Sorts</h2>
        <div style="display: flex; flex-direction: column; gap: 16px; margin-top: 20px;">
            <div style="padding: 12px; background: rgba(100, 255, 218, 0.05); border-radius: 10px; border: 1px solid rgba(100, 255, 218, 0.2);">
                <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 8px;">
                    <span style="font-size: 1.1rem;">🔥 Boule de feu</span>
                    <span style="color: #64ffda;">Niv <?php echo $p['spells']['fireball']['level']; ?></span>
                </div>
                <div style="color: #b0b0b0; font-size: 0.9rem;">
                    Cooldown: <?php echo max(0,$p['spells']['fireball']['cd']); ?> tours
                    <?php if ($p['spells']['fireball']['cd'] > 0): ?>
                        <span style="color: #ff6b6b;">⏳</span>
                    <?php else: ?>
                        <span style="color: #64ffda;">✓ Prêt</span>
                    <?php endif; ?>
                </div>
            </div>
            <div style="padding: 12px; background: rgba(100, 255, 218, 0.05); border-radius: 10px; border: 1px solid rgba(100, 255, 218, 0.2);">
                <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 8px;">
                    <span style="font-size: 1.1rem;">🛡️ Bouclier</span>
                    <span style="color: #64ffda;">Niv <?php echo $p['spells']['shield']['level']; ?></span>
                </div>
                <div style="color: #b0b0b0; font-size: 0.9rem;">
                    Cooldown: <?php echo max(0,$p['spells']['shield']['cd']); ?> tours
                    <?php if ($p['spells']['shield']['cd'] > 0): ?>
                        <span style="color: #ff6b6b;">⏳</span>
                    <?php else: ?>
                        <span style="color: #64ffda;">✓ Prêt</span>
                    <?php endif; ?>
                    <?php if ($p['shieldActive'] > 0): ?>
                        <span style="color: #ffb703; margin-left: 10px;">🛡️ Actif (<?php echo $p['shieldActive']; ?> tours)</span>
                    <?php endif; ?>
                </div>
            </div>
            <div style="padding: 12px; background: rgba(100, 255, 218, 0.05); border-radius: 10px; border: 1px solid rgba(100, 255, 218, 0.2);">
                <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 8px;">
                    <span style="font-size: 1.1rem;">❄️ Glace</span>
                    <span style="color: #64ffda;">Niv <?php echo $p['spells']['ice']['level']; ?></span>
                </div>
                <div style="color: #b0b0b0; font-size: 0.9rem;">
                    Cooldown: <?php echo max(0,$p['spells']['ice']['cd']); ?> tours
                    <?php if ($p['spells']['ice']['cd'] > 0): ?>
                        <span style="color: #ff6b6b;">⏳</span>
                    <?php else: ?>
                        <span style="color: #64ffda;">✓ Prêt</span>
                    <?php endif; ?>
                </div>
            </div>
        </div>
        <?php if ($p['skillPoints'] > 0): ?>
        <div style="margin-top: 24px; padding-top: 20px; border-top: 2px solid rgba(100, 255, 218, 0.3);">
            <p style="margin-bottom: 16px; color: #ffb703; font-weight: 600;">✨ Points disponibles: <?php echo $p['skillPoints']; ?></p>
            <form method="post" style="display: flex; flex-direction: column; gap: 10px;">
                <input type="hidden" name="csrf" value="1">
                <button class="btn btn-upgrade" type="submit" name="action" value="up_fireball">Améliorer 🔥 Boule de feu</button>
                <button class="btn btn-upgrade" type="submit" name="action" value="up_shield">Améliorer 🛡️ Bouclier</button>
                <button class="btn btn-upgrade" type="submit" name="action" value="up_ice">Améliorer ❄️ Glace</button>
            </form>
        </div>
        <?php endif; ?>
    </div>

    <div class="panel log-box">
        <h2 class="panel-title" style="margin-bottom: 16px;">📜 Journal de combat</h2>
        <?php if (empty($_SESSION['rpg']['log'])): ?>
            <div style="color: #b0b0b0; text-align: center; padding: 40px 0;">Le combat commence...</div>
        <?php else: ?>
            <?php foreach ($_SESSION['rpg']['log'] as $line): ?>
                <div><?php echo h($line); ?></div>
            <?php endforeach; ?>
        <?php endif; ?>
    </div>

</div>

<form method="post" style="margin-top:24px;display:flex;gap:12px;justify-content:center;">
    <button class="btn btn-secondary" type="submit" name="action" value="menu">🏠 Menu</button>
    <button class="btn btn-secondary" type="submit" name="action" value="show">📜 Show Games</button>
</form>

<?php endif; ?>

<?php require_once __DIR__ . '/footer.php'; ?>

