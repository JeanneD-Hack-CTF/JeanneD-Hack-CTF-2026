<?php require_once __DIR__ . '/header.php'; ?>
<h1>🏆 Leaderboard</h1>
<?php
$rows = [];
$users = loadUsers();
foreach ($users as $uname => $info) {
    $rpg = $info['rpg'] ?? null;
    if ($rpg) {
        $rows[] = [
            'user' => $uname,
            'level' => (int)($rpg['level'] ?? 1),
            'xp' => (int)($rpg['xp'] ?? 0),
            'depth' => (int)($rpg['depth'] ?? 1),
            'kills' => (int)($rpg['kills'] ?? 0),
            'classLabel' => $rpg['classLabel'] ?? null,
        ];
    }
}
usort($rows, function($a, $b) {
    if ($b['level'] !== $a['level']) return $b['level'] <=> $a['level'];
    if ($b['depth'] !== $a['depth']) return $b['depth'] <=> $a['depth'];
    if ($b['xp'] !== $a['xp']) return $b['xp'] <=> $a['xp'];
    return $b['kills'] <=> $a['kills'];
});
?>
<table style="margin:0 auto;max-width:520px;text-align:left;border-collapse:collapse;">
    <thead>
        <tr>
            <th style="padding:6px;border-bottom:2px solid #2ca39a;">Aventurier</th>
            <th style="padding:6px;border-bottom:2px solid #2ca39a;">Classe</th>
            <th style="padding:6px;border-bottom:2px solid #2ca39a;">Niveau</th>
            <th style="padding:6px;border-bottom:2px solid #2ca39a;">XP</th>
            <th style="padding:6px;border-bottom:2px solid #2ca39a;">Profondeur</th>
            <th style="padding:6px;border-bottom:2px solid #2ca39a;">Kills</th>
        </tr>
    </thead>
    <tbody>
    <?php if (!$rows): ?>
        <tr><td colspan="5" style="padding:6px;">Aucun aventurier classé pour l'instant.</td></tr>
    <?php else: foreach ($rows as $r): ?>
        <tr>
            <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo h($r['user']); ?></td>
            <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo h($r['classLabel'] ?? '—'); ?></td>
            <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo $r['level']; ?></td>
            <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo $r['xp']; ?></td>
            <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo $r['depth']; ?></td>
            <td style="padding:6px;border-bottom:1px solid #163636;"><?php echo $r['kills']; ?></td>
        </tr>
    <?php endforeach; endif; ?>
    </tbody>
 </table>
<?php require_once __DIR__ . '/footer.php'; ?>

