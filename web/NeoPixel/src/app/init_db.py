from pymongo import MongoClient

# Connexion au client MongoDB
client = MongoClient("mongodb://localhost:27017")
db = client["game"]

# Ajouter des données initiales
users = db["users"]
users.insert_many([
    {"username": "admin", "password": "Zb4-J&kn~jT/;Y^Ppc"},
    {"username": "player1", "password": "password1"}
])

print("Base de données MongoDB initialisée avec succès.")
