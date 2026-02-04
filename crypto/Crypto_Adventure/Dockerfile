FROM python:3.11-slim

# Installer socat pour exposer le jeu via TCP
RUN apt-get update && apt-get install -y --no-install-recommends socat && \
    rm -rf /var/lib/apt/lists/*

# Créer un utilisateur non-privilégié
RUN useradd -m ctf

WORKDIR /home/ctf/app

# Copier les fichiers du challenge
COPY game.py .
COPY generate.py .

# Générer les données chiffrées (game_data.py) à l'intérieur de l'image
RUN python3 generate.py && \
    chown -R ctf:ctf /home/ctf/app

# Passer en utilisateur non-privilégié
USER ctf

# Port du service (nc s'y connectera)
EXPOSE 5002

# Lancer le jeu via socat, une instance par connexion
CMD ["sh", "-c", "socat TCP-LISTEN:5002,reuseaddr,fork EXEC:'python3 game.py',pty,stderr,setsid,sane"]

