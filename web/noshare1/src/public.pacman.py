import os
from flask import Flask, jsonify, send_from_directory, request, abort

app = Flask(__name__)
SHARE_DIR = 'shares/public'

def validate_path(path):
    """Check for directory traversal attempts"""
    if '..' in path:
        return True, jsonify({"error": "Invalid path. Directory traversal is not allowed."})
    return False, None

def clean_path(path):
    """Remove leading slashes from path"""
    return path.lstrip('/')

@app.route('/api/folder', methods=['GET'])
def get_folder():
    """Get folder contents"""
    path = request.args.get('path', '')
    is_invalid, error_response = validate_path(path)
    if is_invalid:
        return error_response, 403
    
    safe_path = clean_path(path)
    folder_path = os.path.join(SHARE_DIR, safe_path)
    
    if not os.path.isdir(folder_path):
        return jsonify([])
    
    items = [
        {
            'name': entry,
            'type': 'folder' if os.path.isdir(os.path.join(folder_path, entry)) else 'file'
        }
        for entry in os.listdir(folder_path)
    ]
    return jsonify(items)

@app.route('/api/download', methods=['GET'])
def download_file():
    """Download file from share"""
    path = request.args.get('path', '')
    is_invalid, error_response = validate_path(path)
    if is_invalid:
        return error_response, 403
    
    safe_path = clean_path(path)
    
    try:
        return send_from_directory(SHARE_DIR, safe_path, as_attachment=True)
    except FileNotFoundError:
        abort(404)

if __name__ == '__main__':
    app.run(debug=False, port=8888, host='127.0.0.13')