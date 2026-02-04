# No share - Level 3

**Difficulté**: Difficile
**Auteur**: kacihmd
**Flag**: JDHACK{d0t_0n3_f1lt3r_byp4ss3d}

## Description

Après de multiples compromissions de leur système de partage de fichiers, nos ennemis ont mis en place des mesures de sécurité renforcées. Cette troisième itération de leur système de défense intègre désormais des mécanismes de filtrage affinés qui ciblent des motifs spécifiques d'adresses IP. Les administrateurs pensent avoir enfin comblé toutes les failles en désactivant la résolution DNS.

```python
# DNS resolution is now disabled
def deny(share):
     return 'secret.pacman' in share.lower() or 'localhost' in share or '.1' in share or ':' in share
```

---

After multiple breaches of their file sharing system, our enemies have implemented wider security measures. This third iteration of their defense system now features refined filtering mechanisms that target specific IP address patterns. The administrators believe they have finally closed all loopholes by disabling DNS resolutions.

```python
# DNS resolution is now disabled
def deny(share):
     return 'secret.pacman' in share.lower() or 'localhost' in share or '.1' in share or ':' in share
```
