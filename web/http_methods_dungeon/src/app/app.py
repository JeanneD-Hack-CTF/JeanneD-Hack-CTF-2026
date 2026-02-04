from flask import Flask, request, make_response, session, render_template
import secrets
import time

app = Flask(__name__)
app.secret_key = secrets.token_hex(16)

FLAG = "FLAG[HTTP_METHODS_SEQUENCE_MASTER]"
# Séquence secrète: TRACE(1) - PATCH(2) - DELETE(3) - OPTIONS(4) - TRACE(5) - PUT(6) - PUT(7)
SECRET_SEQUENCE = ["TRACE", "PATCH", "DELETE", "OPTIONS", "TRACE", "PUT", "PUT"]

@app.route("/", methods=["GET", "POST", "PUT", "DELETE", "OPTIONS", "PATCH", "TRACE", "HEAD"])
def dungeon_gate():
    if request.method == "GET":
        session.clear()
        return render_template("index.html", 
                              message="🏰 Welcome to the HTTP Methods Dungeon!<br><br>🔮 The ancient gateway requires a specific sequence of HTTP methods to unlock.<br><br>💡 Find the pattern and execute the correct sequence!",
                              hint="",
                              progress=0)

    # Initialiser la session si nécessaire
    if 'sequence_progress' not in session:
        session['sequence_progress'] = 0
        session['start_time'] = time.time()
    
    current_progress = session['sequence_progress']
    current_method = request.method
    
    # Vérifier si la méthode actuelle correspond à la séquence
    if current_progress < len(SECRET_SEQUENCE):
        expected_method = SECRET_SEQUENCE[current_progress]
        
        if current_method == expected_method:
            # Méthode correcte
            session['sequence_progress'] += 1
            current_progress = session['sequence_progress']
            
            if current_progress >= len(SECRET_SEQUENCE):
                # Séquence complète - VICTOIRE!
                session.clear()
                return render_template("index.html",
                                      message="🎉 CONGRATULATIONS! 🎉<br><br>🏆 You have successfully unlocked the HTTP Gateway!<br><br>🔑 The ancient sequence has been completed!<br><br>🚀 You are now a master of HTTP methods!<br><br>🏴 JDHACK{M4S73r_OF_h7Tp_ME7h0D5} 🏴",
                                      hint="",
                                      progress=100)
            else:
                # Progression dans la séquence
                next_method = SECRET_SEQUENCE[current_progress]
                progress_percent = int((current_progress / len(SECRET_SEQUENCE)) * 100)
                
                messages = {
                    "TRACE": "🔍 TRACE method detected! You're tracing the path...",
                    "PATCH": "🔧 PATCH method applied! Making modifications...",
                    "DELETE": "🗑️ DELETE method executed! Removing obstacles...",
                    "OPTIONS": "⚙️ OPTIONS method invoked! Checking possibilities...",
                    "PUT": "📝 PUT method used! Updating the gateway state...",
                    "POST": "📤 POST method sent! Delivering data...",
                    "HEAD": "👁️ HEAD method requested! Checking headers..."
                }
                
                return render_template("index.html",
                                      message=f"✅ Correct method! {messages.get(current_method, 'Method executed!')}<br><br>🎯 Next method needed: <strong>{next_method}</strong><br><br>📊 Progress: {current_progress}/{len(SECRET_SEQUENCE)}",
                                      hint=f"💡 Hint: The sequence follows a pattern. Each method has a specific number in the sequence.",
                                      progress=progress_percent)
        else:
            # Mauvaise méthode - reset
            expected_method = SECRET_SEQUENCE[current_progress]
            session['sequence_progress'] = 0
            return render_template("index.html",
                                  message=f"❌ Wrong method! <br><br>",
                                  hint="💡 Hint: The sequence starts with TRACE method. Each method has a specific position.",
                                  progress=0)
    else:
        # Séquence déjà complétée
        return render_template("index.html",
                              message="🎉 You have already completed the sequence!<br><br>🏆 The gateway remains unlocked!",
                              hint="",
                              progress=100)

@app.route("/flag", methods=["GET"])
def get_flag():
    if 'sequence_progress' in session and session['sequence_progress'] >= len(SECRET_SEQUENCE):
        return f"🎉 {FLAG} 🎉"
    else:
        return "❌ Complete the HTTP method sequence first!", 403

if __name__ == "__main__":
    app.run(debug=True, host="0.0.0.0", port=80)