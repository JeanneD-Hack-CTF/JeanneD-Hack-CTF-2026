# No share - Level 1

**Difficulté**: Facile
**Auteur**: kacihmd
**Flag**: JDHACK{n0_sh4r3_4cc3ss_byp4ss3d}

## Description

Nos ennemis hébergent un système de partage de fichiers qui, en apparence, met à disposition du contenu destiné aux passionnés de jeux. En réalité, un partage privé renferme des jeux crackés, des exploits destructeurs et des binaires interdits. Jeanne fait appel à vos talents pour percer les secrets de ce partage.

Un chevalier de l'ordre a déjà réussi à exfiltrer la fonction deny utilisée ; c'est maintenant à vous d'agir. Achevez le travail, accomplissez la mission.

```python
def deny(share):
    return 'secret.pacman' in share.lower()
```

---

Our enemies hosted a file sharing system which on surface exposes content for gaming enthusiasts. However in reality, a private share contains cracked games, destructive universal exploits and forbidden binaries. Jeanne requests your talents to uncover the secrets behind this share. 

A knight of the order already succeeded to exfiltrate the deny function in use, this is your turn now to act. Finish the work, complete the mission.

```python
def deny(share):
    return 'secret.pacman' in share.lower()
```


