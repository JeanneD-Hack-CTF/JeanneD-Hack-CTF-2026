#!/usr/bin/env python3
"""
🎮 Crypto Adventure - Jeu d'aventure avec déchiffrement 🎮
"""

import os
import string

# Couleurs ANSI
class Colors:
    CYAN = '\033[96m'
    GREEN = '\033[92m'
    YELLOW = '\033[93m'
    RED = '\033[91m'
    BLUE = '\033[94m'
    END = '\033[0m'
    BOLD = '\033[1m'

# Importer les données chiffrées
try:
    from game_data import (
        ENCRYPTED_MESSAGE_1,
        ENCRYPTED_MESSAGE_2,
        ENCRYPTED_FLAG_HEX,
        EXPECTED_FLAG,
        SUBSTITUTION_KEY,
    )
except ImportError:
    print("❌ Erreur : Le fichier game_data.py est manquant !")
    print("   Lance d'abord : python3 generate.py")
    exit(1)

def clear_screen():
    """Efface l'écran"""
    try:
        os.system('clear' if os.name != 'nt' else 'cls')
    except:
        print("\n" * 50)

def print_title():
    """Affiche le titre"""
    title = f"""
{Colors.CYAN}{Colors.BOLD}
╔═══════════════════════════════════════════════════════╗
║                                                       ║
║          🎮 CRYPTO ADVENTURE 🎮                       ║
║                                                       ║
║     Un donjon rempli de messages chiffrés             ║
║     Déchiffre-les pour progresser !                   ║
║                                                       ║
╚═══════════════════════════════════════════════════════╝
{Colors.END}
"""
    print(title)

def caesar_decrypt(text, shift):
    """Déchiffre César"""
    result = ""
    for char in text:
        if char.isalpha():
            ascii_offset = 65 if char.isupper() else 97
            shifted = (ord(char) - ascii_offset - shift) % 26
            result += chr(shifted + ascii_offset)
        else:
            result += char
    return result

def substitution_decrypt(text, key_map):
    """Déchiffre substitution"""
    reverse_key = {v: k for k, v in key_map.items()}
    result = ""
    for char in text:
        if char.isalpha():
            if char.isupper():
                result += reverse_key.get(char, char)
            else:
                result += reverse_key.get(char.upper(), char).lower()
        else:
            result += char
    return result

def create_substitution_map(key_str):
    """Crée un dictionnaire de substitution depuis la clé"""
    alphabet = string.ascii_uppercase
    return dict(zip(alphabet, key_str))

def room_1():
    """Première salle : Chiffrement de César"""
    clear_screen()
    print_title()
    
    art = f"""
{Colors.YELLOW}
    ╔═══════════════════════════════════╗
    ║                                   ║
    ║      🚪 SALLE 1 - PORTE FERMÉE   ║
    ║                                   ║
    ║   Un message est gravé sur le mur ║
    ║                                   ║
    ╚═══════════════════════════════════╝
{Colors.END}
"""
    print(art)
    
    print(f"{Colors.BOLD}{Colors.CYAN}╔═══ SALLE 1 ═══╗{Colors.END}")
    print(f"{Colors.GREEN}Tu arrives devant une porte fermée.{Colors.END}")
    print(f"{Colors.GREEN}Sur le mur, un message chiffré est gravé :{Colors.END}\n")
    
    print(f"{Colors.RED}Message chiffré : {ENCRYPTED_MESSAGE_1}{Colors.END}\n")
    print(f"{Colors.BOLD}Pour ouvrir la porte, déchiffre ce message !{Colors.END}\n")
    
    attempts = 0
    max_attempts = 5
    
    while attempts < max_attempts:
        print(f"{Colors.BOLD}Quel est le message déchiffré ?{Colors.END}")
        answer = input(f"{Colors.YELLOW}> {Colors.END}").strip().upper()
        
        # Vérifier avec différents décalages
        for shift in range(1, 26):
            decrypted = caesar_decrypt(ENCRYPTED_MESSAGE_1, shift)
            if answer == decrypted:
                print(f"\n{Colors.GREEN}✅ Correct ! Le message était : {decrypted}{Colors.END}")
                print(f"{Colors.GREEN}🔓 La porte s'ouvre !{Colors.END}\n")
                input(f"{Colors.YELLOW}Appuie sur ENTRÉE pour continuer...{Colors.END}")
                return True
        
        attempts += 1
        if attempts < max_attempts:
            print(f"\n{Colors.RED}❌ Incorrect ! Essaie encore ({attempts}/{max_attempts}){Colors.END}\n")
        else:
            print(f"\n{Colors.RED}❌ Trop d'essais ! Tu devras retenter ta chance plus tard...{Colors.END}")
            return False
    
    return False

def room_2():
    """Deuxième salle : Substitution"""
    clear_screen()
    print_title()
    
    art = f"""
{Colors.YELLOW}
    ╔═══════════════════════════════════╗
    ║                                   ║
    ║      🚪 SALLE 2 - PORTE FERMÉE    ║
    ║                                   ║
    ║   Un autre message chiffré...     ║
    ║                                   ║
    ╚═══════════════════════════════════╝
{Colors.END}
"""
    print(art)
    
    print(f"{Colors.BOLD}{Colors.CYAN}╔═══ SALLE 2 ═══╗{Colors.END}")
    print(f"{Colors.GREEN}Tu arrives devant une deuxième porte.{Colors.END}")
    print(f"{Colors.GREEN}Un nouveau message chiffré t'attend :{Colors.END}\n")
    
    print(f"{Colors.RED}Message chiffré : {ENCRYPTED_MESSAGE_2}{Colors.END}\n")
    
    # Clé de substitution (utilisée en interne pour la vérification)
    sub_map = create_substitution_map(SUBSTITUTION_KEY)
    print(f"{Colors.CYAN}💡 Pour déchiffrer, utilise cette clé de substitution :{Colors.END}")
    print(f"{Colors.BOLD}Pour ouvrir la porte, déchiffre ce message !{Colors.END}\n")
    
    attempts = 0
    max_attempts = 3
    
    while attempts < max_attempts:
        print(f"{Colors.BOLD}Quel est le message déchiffré ?{Colors.END}")
        answer = input(f"{Colors.YELLOW}> {Colors.END}").strip().upper()
        
        decrypted = substitution_decrypt(ENCRYPTED_MESSAGE_2, sub_map)
        if answer == decrypted:
            print(f"\n{Colors.GREEN}✅ Correct ! Le message était : {decrypted}{Colors.END}")
            print(f"{Colors.GREEN}🔓 La porte s'ouvre !{Colors.END}\n")
            input(f"{Colors.YELLOW}Appuie sur ENTRÉE pour continuer...{Colors.END}")
            return True
        
        attempts += 1
        if attempts < max_attempts:
            print(f"\n{Colors.RED}❌ Incorrect ! Essaie encore ({attempts}/{max_attempts}){Colors.END}\n")
        else:
            print(f"\n{Colors.RED}❌ Trop d'essais ! Tu devras retenter ta chance plus tard...{Colors.END}")
            return False
    
    return False

def room_3():
    """Troisième salle : Flag final"""
    clear_screen()
    print_title()
    
    art = f"""
{Colors.YELLOW}
    ╔═══════════════════════════════════╗
    ║                                   ║
    ║        🏆 SALLE FINALE 🏆         ║
    ║                                   ║
    ║   Le trésor t'attend !            ║
    ║                                   ║
    ╚═══════════════════════════════════╝
{Colors.END}
"""
    print(art)
    
    print(f"{Colors.BOLD}{Colors.CYAN}╔═══ SALLE FINALE ═══╗{Colors.END}")
    print(f"{Colors.GREEN}Tu arrives dans la salle du trésor !{Colors.END}")
    print(f"{Colors.GREEN}Un dernier message chiffré protège le flag :{Colors.END}\n")
    
    print(f"{Colors.RED}Message chiffré (hex) : {ENCRYPTED_FLAG_HEX}{Colors.END}\n")
    print(f"{Colors.BOLD}Déchiffre ce message pour obtenir le FLAG !{Colors.END}\n")
    
    attempts = 0
    max_attempts = 5
    
    while attempts < max_attempts:
        print(f"{Colors.BOLD}Quel est le flag ? (format JDHACK{{...}}){Colors.END}")
        answer = input(f"{Colors.YELLOW}> {Colors.END}").strip()
        
        if answer == EXPECTED_FLAG:
            print(f"\n{Colors.GREEN}✅ FLAG CORRECT !{Colors.END}")
            print(f"{Colors.GREEN}🏆 {EXPECTED_FLAG} 🏆{Colors.END}\n")
            return True
        
        attempts += 1
        if attempts < max_attempts:
            print(f"\n{Colors.RED}❌ Incorrect ! Essaie encore ({attempts}/{max_attempts}){Colors.END}\n")
        else:
            print(f"\n{Colors.RED}❌ Trop d'essais ! Tu devras retenter ta chance plus tard...{Colors.END}")
            return False
    
    return False

def victory():
    """Écran de victoire"""
    clear_screen()
    victory_art = f"""
{Colors.GREEN}{Colors.BOLD}
╔═══════════════════════════════════════════════════════╗
║                                                       ║
║              🎉 FÉLICITATIONS ! 🎉                    ║
║                                                       ║
║     Tu as déchiffré tous les messages et             ║
║     récupéré le flag secret !                        ║
║                                                       ║
║              🏆 {EXPECTED_FLAG} 🏆                    ║
║                                                       ║
║     Tu maîtrises maintenant les bases de la          ║
║     cryptographie classique !                        ║
║                                                       ║
╚═══════════════════════════════════════════════════════╝
{Colors.END}
"""
    print(victory_art)
    input(f"{Colors.YELLOW}Appuie sur ENTRÉE pour quitter...{Colors.END}")

def main():
    """Fonction principale"""
    try:
        clear_screen()
        print_title()
        
        print(f"{Colors.BOLD}{Colors.CYAN}╔═══ INTRODUCTION ═══╗{Colors.END}")
        print(f"{Colors.GREEN}Bienvenue dans Crypto Adventure !{Colors.END}")
        print(f"{Colors.GREEN}Tu dois traverser 3 salles en déchiffrant des messages.{Colors.END}\n")
        print(f"{Colors.YELLOW}💡 Chaque salle utilise un type de chiffrement différent.{Colors.END}\n")
        input(f"{Colors.YELLOW}Appuie sur ENTRÉE pour commencer...{Colors.END}")
        
        # Salle 1
        if not room_1():
            print(f"\n{Colors.RED}Tu n'as pas réussi la première salle...{Colors.END}")
            return
        
        # Salle 2
        if not room_2():
            print(f"\n{Colors.RED}Tu n'as pas réussi la deuxième salle...{Colors.END}")
            return
        
        # Salle 3
        if room_3():
            victory()
        else:
            print(f"\n{Colors.RED}Tu n'as pas réussi à récupérer le flag...{Colors.END}")
    
    except KeyboardInterrupt:
        print(f"\n\n{Colors.YELLOW}Jeu interrompu. À bientôt !{Colors.END}")
    except Exception as e:
        print(f"\n{Colors.RED}Erreur : {e}{Colors.END}")

if __name__ == "__main__":
    main()
