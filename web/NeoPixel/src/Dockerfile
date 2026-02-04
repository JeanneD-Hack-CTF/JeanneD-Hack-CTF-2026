# Utiliser une image de base Debian
FROM debian:bullseye

# Installer les dépendances nécessaires
RUN apt-get update && apt-get install -y \
    wget curl tar python3 python3-pip python3-venv && \
    rm -rf /var/lib/apt/lists/*

# Télécharger et installer MongoDB
RUN wget -qO /tmp/mongodb.tgz https://fastdl.mongodb.org/linux/mongodb-linux-x86_64-debian11-6.0.5.tgz && \
    mkdir -p /usr/local/mongodb && \
    tar -xzf /tmp/mongodb.tgz -C /usr/local/mongodb --strip-components=1 && \
    rm /tmp/mongodb.tgz && \
    mkdir -p /data/db

# Ajouter MongoDB au PATH
ENV PATH="/usr/local/mongodb/bin:$PATH"

# Définir le répertoire de travail pour Flask
WORKDIR /app

# Copier les fichiers de l'application
COPY requirements.txt requirements.txt
COPY ./app .

# Installer les dépendances Python
RUN pip install -r requirements.txt

# Créer le répertoire de données pour MongoDB
RUN mkdir -p /data/db

# Exposer les ports pour Flask et MongoDB
EXPOSE 5000 27017

# Démarrer MongoDB et l'app Flask via gunicorn (prod)
CMD ["sh", "-c", "mongod --bind_ip 0.0.0.0 --fork --logpath /var/log/mongodb.log && sleep 3 && python3 init_db.py && gunicorn --bind 0.0.0.0:5000 app:app"]
