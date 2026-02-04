import os
from flask import Flask, jsonify, send_from_directory, request, abort

app = Flask(__name__)

def validate_path(path):
    return '..' in path, jsonify({"error": "Invalid path. Directory traversal is not allowed."})

def clean_path(path):
    return path.lstrip('/')

@app.route('/api/folder', methods=['GET'])
def get_folder():
    path = request.args.get('path', '')
    result, error_response = validate_path(path)
    if result:
        return error_response, 403
    safe_path = clean_path(path)
    folder_path = os.path.join('shares/private', safe_path)
    if not os.path.isdir(folder_path):
        return jsonify([])
    items = [
        {'name': entry, 'type': 'folder' if os.path.isdir(os.path.join(folder_path, entry)) else 'file'}
        for entry in os.listdir(folder_path)
    ]
    return jsonify(items)

@app.route('/api/download', methods=['GET'])
def download_file():
    path = request.args.get('path', '')
    result, error_response = validate_path(path)
    if result:
        return error_response, 403
    safe_path = clean_path(path)
    file_path = os.path.join('shares/private', safe_path)
    print(file_path)
    if not os.path.isfile(file_path):
        abort(404)
    return send_from_directory('shares/private', safe_path, as_attachment=True)

if __name__ == '__main__':
    app.run(host="127.0.0.1", debug=False, port=8888)