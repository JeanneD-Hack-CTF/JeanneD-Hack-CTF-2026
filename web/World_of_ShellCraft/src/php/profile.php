<?php require_once __DIR__ . '/header.php'; ?>
<?php requireLogin(); ?>
<?php
$users = loadUsers();
$username = currentUser();
$message = '';

$safeUser = preg_replace('/[^a-z0-9_\-]/i', '', $username);

$uploadMaxBytes = 2 * 1024 * 1024; // 2 MB max

if ($_SERVER['REQUEST_METHOD'] === 'POST' && isset($_FILES['avatar'])) {
    $file = $_FILES['avatar'];

    $ext = strtolower(pathinfo($file['name'], PATHINFO_EXTENSION));

    if ($file['error'] !== UPLOAD_ERR_OK) {
        $message = 'Erreur d\'upload (code d\'erreur).';
    } else {
        // Dossier avatars (temp & final dans le même dossier)
        $avatarsDir = __DIR__ . '/avatars';
        if (!is_dir($avatarsDir)) {
            // créer avec permissions restrictives pour le dossier
            mkdir($avatarsDir, 0755, true);
        }

        $baseName = $safeUser;

        // Nom temporaire basé sur le hash du nom d'origine (pour l'upload/race)
        $tmpName = hash('sha256', $file['name']);
        $tmpPath = $avatarsDir . DIRECTORY_SEPARATOR . $tmpName . '.' . $ext;
        $status=move_uploaded_file($file['tmp_name'], $tmpPath);
        // restreindre permissions du fichier temporaire (pas tant que ça en fait) 
        chmod($tmpPath, 0644);

        // Attendre volontairement (CTF / TOCTOU)
        sleep(2);
        // Déplacer tout de suite vers avatars/ en mode temporaire
        if (!$status) {
            $message = 'Impossible de créer le fichier temporaire.';
        } else {

            // --- Vérifications ---
            $ok = true;

            // Taille
            $size = filesize($tmpPath);
            if ($size === false || $size === 0 || $size > $uploadMaxBytes) {
                $ok = false;
                $message = 'Fichier trop grand ou taille invalide (max 2 Mo).';
            }

            // Type MIME via finfo
            if ($ok) {
                $finfo = finfo_open(FILEINFO_MIME_TYPE);
                $mime = finfo_file($finfo, $tmpPath);
                finfo_close($finfo);

                $allowedMime = ['image/png', 'image/jpeg'];
                if (!in_array($mime, $allowedMime, true)) {
                    $ok = false;
                    $message = 'Type MIME non autorisé (seuls PNG/JPEG).';
                }
            }

            // Vérification binaire d'image (exif_imagetype + getimagesize)
            $info = @getimagesize($tmpPath);
            if ($info === false) {
                $ok = false;
                $message = 'Le fichier n\'est pas une image valide.';
            } else {
                $mime = $info['mime'] ?? '';
                if ($mime !== 'image/png' && $mime !== 'image/jpeg') {
                    $ok = false;
                    $message = 'Le fichier n\'est pas une image PNG/JPEG valide.';
                }
            }


            if ($ok) {
                // Déduire extension à partir du type détecté
                $ext = ($imgType === IMAGETYPE_PNG) ? 'png' : 'jpg';

                // Préparer nom final (éviter écrasement : ajouter _1, _2 ... si nécessaire)
                $counter = 0;
                do {
                    $suffix = $counter === 0 ? '' : '_' . $counter;
                    $finalName = $baseName . $suffix . '.' . $ext;
                    $finalPath = $avatarsDir . DIRECTORY_SEPARATOR . $finalName;
                    $counter++;
                } while (file_exists($finalPath));

                // Renommer .tmp -> final
                if (rename($tmpPath, $finalPath)) {
                    @chmod($finalPath, 0644);

                    // Mise à jour utilisateur (adapter selon ton implémentation)
                    // $users[$username]['avatar'] = '/avatars/' . $finalName;
                    // saveUsers($users);

                    // ✅ Mise à jour de l'utilisateur et sauvegarde
                    $users[$username]['avatar'] = '/avatars/' . $finalName;
                    saveUsers($users);
                    $message = 'Avatar mis à jour avec succès : ' . $finalName;
                } else {
                    // échec rename -> supprimer tmp
                    @unlink($tmpPath);
                    $message = 'Erreur lors du déplacement du fichier.';
                }
            } else {
                // validation échouée -> supprimer le .tmp
                @unlink($tmpPath);
                // $message déjà défini selon l'erreur
            }
        }
    }
}

$avatar = $users[$username]['avatar'] ?: '';
?>
<h1>🧝 Profil</h1>
<?php if ($message): ?><p><?php echo h($message); ?></p><?php endif; ?>
<p>Nom d'utilisateur: <strong><?php echo h($username); ?></strong></p>
<?php if ($avatar): ?>
    <p><img class="big" src="<?php echo h($avatar); ?>" alt="avatar"></p>
<?php endif; ?>
<form method="post" enctype="multipart/form-data">
    <input type="file" name="avatar" accept="image/*" required>
    <input type="submit" value="Mettre à jour l'avatar">
    <p style="font-size:12px">PNG/JPG uniquement</p>
<?php require_once __DIR__ . '/footer.php'; ?>

