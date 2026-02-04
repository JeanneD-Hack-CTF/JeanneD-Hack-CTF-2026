# No share - Level 2

**Difficulté**: Moyen
**Auteur**: kacihmd
**Flag**: JDHACK{v4l1d4t0rs_c4n_b3_byp4ss3d}

## Description

Après la première compromission de leur système de partage de fichiers, nos ennemis ont renforcé leurs défenses. Ce système de partage amélioré intègre désormais des mécanismes de validation supplémentaires afin d'empêcher tout accès non autorisé à leur coffre secret.

```python
def deny(share):
     return 'secret.pacman' in share.lower() or 'localhost' in share or '1' in share or ':' in share
```

---

After the first breach of their file sharing system, our enemies have strengthened their defenses. This enhanced file sharing system now includes further validation mechanisms to prevent unauthorized access to their secret vault.

```python
def deny(share):
     return 'secret.pacman' in share.lower() or 'localhost' in share or '1' in share or ':' in share
```
