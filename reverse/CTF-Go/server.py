"""
Bomb CTF Challenge Server
"""

from typing import Optional, Dict, Any
from flask import Flask, session, request, jsonify, send_from_directory
from flask import render_template, redirect, url_for
from flask import session as flask_session
from flask_cors import CORS
import os
import hashlib
import secrets
import ctypes
import threading
import time

# Configuration constants
MAX_ATTEMPTS: int = 3
POW_DIFFICULTY: int = 4  # Number of leading hex zeros required
LIB_PATH: str = './libpasscode.so'
PINCODE_PATH: str = 'pincode.txt'
ADMIN_PASSWORD: str = os.environ.get('ADMIN_PASSWORD', 'changeme!')
FLAG: str = os.environ.get('FLAG', 'JDHACK{not_a_real_flag}')

# Initialize Flask app
app = Flask(__name__)
app.secret_key = os.urandom(24)
CORS(app)

# Load shared library
LIB = ctypes.CDLL(LIB_PATH)
LIB.check_flag.argtypes = [ctypes.c_char_p]
LIB.check_flag.restype = ctypes.c_int
LIB.arm_bomb.restype = ctypes.c_int
LIB.get_error_message.restype = ctypes.c_char_p


def is_admin_authenticated() -> bool:
    """Check if the current session is authenticated as admin."""
    return flask_session.get('admin_authenticated', False)


def get_current_slot() -> int:
    """
    Calculate the current 10-minute time slot (0-143).
    
    Returns:
        int: Current slot index based on time since epoch
    """
    now = int(time.time())
    minutes_since_epoch = now // 60
    minutes_since_day = minutes_since_epoch % (24 * 60)
    return minutes_since_day // 10


def read_pincode_line(index: int) -> Optional[str]:
    """
    Read a specific line from the pincode file.
    
    Args:
        index: Line index to read (0-based)
        
    Returns:
        str: The PIN at the specified index, or None if not found
    """
    try:
        with open(PINCODE_PATH, 'r') as f:
            for i in range(index + 1):
                line = f.readline()
                if not line:
                    return None
            return line.strip()
    except (FileNotFoundError, IOError):
        return None


@app.route('/')
def root() -> str:
    """Serve the main bomb challenge page."""
    return send_from_directory('.', 'index.html')


@app.route('/api/pow_challenge', methods=['GET'])
def pow_challenge() -> jsonify:
    """
    Generate a Proof of Work challenge.
    
    Returns:
        JSON response with nonce and difficulty
    """
    nonce = secrets.token_hex(16)
    session['pow_nonce'] = nonce
    return jsonify({
        'nonce': nonce,
        'difficulty': POW_DIFFICULTY
    })


@app.route('/api/check_pin', methods=['POST'])
def check_pin() -> jsonify:
    """
    Verify a PIN code with Proof of Work validation.
    
    Returns:
        JSON response with result message and state
    """
    # Initialize session state if needed
    if 'attempts' not in session:
        session['attempts'] = 0
        session['exploded'] = False
    
    # Check if bomb has already exploded
    if session.get('exploded', False):
        return jsonify({
            'message': 'BOOM! Bomb exploded!',
            'attempts': session['attempts'],
            'exploded': True
        })
    
    # Parse request data
    data: Dict[str, Any] = request.get_json()
    pin: str = data.get('pin', '')
    nonce: str = data.get('nonce')
    solution: str = data.get('solution')
    
    # Validate Proof of Work
    expected_nonce = session.get('pow_nonce')
    difficulty = session.get('pow_difficulty', POW_DIFFICULTY)
    
    if not (nonce and solution and nonce == expected_nonce):
        return jsonify({
            'message': 'Missing or invalid PoW challenge',
            'attempts': session['attempts'],
            'exploded': False
        }), 400
    
    # Verify Proof of Work solution
    hash_input = (nonce + solution).encode()
    hash_result = hashlib.sha256(hash_input).hexdigest()
    if not hash_result.startswith('0' * difficulty):
        return jsonify({
            'message': 'Invalid PoW solution',
            'attempts': session['attempts'],
            'exploded': False
        }), 400
    
    # Invalidate challenge after use
    session.pop('pow_nonce', None)
    session.pop('pow_difficulty', None)
    
    # Verify PIN using shared library
    result: int = LIB.check_flag(pin.encode('utf-8'))
    
    if result < 0:
        # Handle special error codes (e.g., version request)
        msg: str = LIB.get_error_message(result).decode('utf-8')
        return jsonify({
            'message': msg,
            'attempts': session['attempts'],
            'exploded': False
        })
    elif result == 1:
        # PIN is correct - disarm the bomb
        session['attempts'] = 0
        session['exploded'] = False
        return jsonify({
            'message': FLAG,
            'attempts': 0,
            'exploded': False
        })
    else:
        # PIN is incorrect - increment attempt counter
        session['attempts'] += 1
        
        if session['attempts'] >= MAX_ATTEMPTS:
            # Too many attempts - bomb explodes
            session['exploded'] = True
            return jsonify({
                'message': 'BOOM! Bomb exploded!',
                'attempts': session['attempts'],
                'exploded': True
            })
        else:
            # Show remaining attempts
            remaining = MAX_ATTEMPTS - session['attempts']
            return jsonify({
                'message': f'Wrong PIN! Attempts left: {remaining}',
                'attempts': session['attempts'],
                'exploded': False
            })


@app.route('/api/reset', methods=['POST'])
def api_reset() -> tuple:
    """
    Reset the bomb state for the current session.
    
    Returns:
        Empty response with 204 status code
    """
    session['attempts'] = 0
    session['exploded'] = False
    return ('', 204)

if __name__ == '__main__':
    # Initialize the bomb on startup
    LIB.arm_bomb()
    
    # Start the Flask development server
    app.run(host='0.0.0.0', port=7000) 
