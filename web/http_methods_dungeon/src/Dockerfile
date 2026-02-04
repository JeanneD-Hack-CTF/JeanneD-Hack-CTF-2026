# Utilise une image python officielle légère
FROM python:3.11-slim

# Set le répertoire de travail
WORKDIR /app

# Copie les fichiers requirements et app.py
COPY requirements.txt .
COPY ./app .

# Installe les dépendances
RUN pip install --no-cache-dir -r requirements.txt

# Expose le port sur lequel l'app sera servie
EXPOSE 80

# Commande pour lancer l'app avec gunicorn (prod)
CMD ["gunicorn", "--bind", "0.0.0.0:80", "app:app"]
