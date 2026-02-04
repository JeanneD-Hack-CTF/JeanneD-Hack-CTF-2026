from flask import Flask, request, render_template, redirect, url_for, flash, session
from pymongo import MongoClient
import json

app = Flask(__name__)
app.secret_key = "aegfh17b8fdBz48165dv1s1v6ds191"  # Clé secrète pour gérer les sessions

# Connexion au client MongoDB
client = MongoClient("mongodb://localhost:27017")
db = client["game"]
collection = db["users"]

# Ajouter un utilisateur admin par défaut si la collection est vide
def init_admin_user():
    if collection.count_documents({}) == 0:
        # Crée un utilisateur admin par défaut
        collection.insert_one({
            "username": "admin",
            "password": "adminpassword",  # Choisir un mot de passe sécurisé
            "role": "admin"
        })

@app.route("/")
def index():
    return render_template("index.html")

@app.route("/login", methods=["GET", "POST"])
def login():
    if request.method == "POST":
        if request.is_json:
            data = request.get_json()  # Récupère le contenu JSON de la requête
            username = data.get("username")
            password = data.get("password")

            query = {"username": username, "password": password}
            user = collection.find_one(query)

            if user:
                session["username"] = user["username"]
                session["role"] = user.get("role", "user")
                flash(f"Bienvenue, {user['username']}! Connexion réussie.")
                return "Connexion réussie", 200  # Réponse texte simple
            else:
                return "NoSQL : Nom d'utilisateur ou mot de passe incorrect.", 401  # Réponse texte simple

        return "NoSQL : La requête doit être au format JSON.", 400  # Réponse texte simple si la requête n'est pas JSON
    
    # Si la méthode est GET, on renvoie simplement le formulaire de connexion
    return render_template("login.html")

@app.route("/register", methods=["GET", "POST"])
def register():
    if request.method == "POST":
        username = request.form.get("username")
        password = request.form.get("password")

        if collection.find_one({"username": username}):
            flash("Nom d'utilisateur déjà pris.")
        else:
            # Si le username est "admin", l'utilisateur sera enregistré avec le rôle admin
            role = "admin" if username == "admin" else "user"
            collection.insert_one({"username": username, "password": password, "role": role})
            flash("Inscription réussie.")
            return redirect(url_for("login"))
    return render_template("register.html")

@app.route('/game')
def game():
    return render_template('game_selection.html')

@app.route('/game/space-invaders')
def space_invaders():
    return render_template('game.html')

@app.route('/game/snake')
def snake():
    return render_template('game2.html')

@app.route("/profil")
def profil():
    # Vérifier si l'utilisateur est connecté avant d'afficher la page de profil
    if "username" in session:
        username = session["username"]
        user = collection.find_one({"username": username})

        if user:
            # Vérifier si l'utilisateur est un admin et lui montrer le flag
            if user["role"] == "admin":
                flag = "JDHACK{N0$Q1i_!5_4L5O_fUN_4re0}"  # Remplacer par ton vrai flag
            else:
                flag = None
        else:
            flash("Vous devez être connecté pour accéder à votre profil.")
            return redirect(url_for("login"))

        return render_template("profil.html", user=user, flag=flag)
    else:
        flash("Vous devez être connecté pour accéder à votre profil.")
        return redirect(url_for("login"))

@app.route("/logout")
def logout():
    session.pop("username", None)  # Déconnecte l'utilisateur en supprimant la session
    session.pop("role", None)  # Supprime aussi le rôle
    flash("Déconnexion réussie.")
    return redirect(url_for("login"))

if __name__ == "__main__":
    init_admin_user()  # Initialise un utilisateur admin si aucun utilisateur n'est trouvé
    app.run(debug=True, host="0.0.0.0", port=5000)

