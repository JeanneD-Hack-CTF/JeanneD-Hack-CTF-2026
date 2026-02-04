import os
import requests
import validators
from flask import Flask, jsonify, send_from_directory, request, abort, make_response, redirect, url_for

app = Flask(__name__)

SHARE_PORT = 8888

shares = {
    "public.pacman": "172.45.16.23",
    "secret.pacman": "127.0.0.1"
}

@app.route('/', methods=['GET'])
def index():
    return send_from_directory('./', 'index.html')

@app.route('/css/<path:filename>')
def serve_css(filename):
    return send_from_directory('css', filename)

@app.route('/js/<path:filename>')
def serve_js(filename):
    return send_from_directory('js', filename)

@app.errorhandler(404)
def not_found(e):
  return serve_404()

@app.route('/404.html')
def serve_404():
    return send_from_directory('./', '404.html'), 404

@app.route('/shares', methods=['GET'])
def get_shares():
    return jsonify([{"host": host, "ip": ip} for host, ip in shares.items()])

def deny(share):
     return 'secret.pacman' in share.lower() or 'localhost' in share or '1' in share or ':' in share

@app.route('/api/folder', methods=['GET'])
def get_folder():
    path = request.args.get('path', '')
    share = request.args.get('share', 'public.pacman')

    if not validators.domain(share):
        return jsonify({"error": "Invalid share name."}), 400

    if (deny(share)):
        return jsonify({"error": f"Access to {share} is forbidden."}), 403

    try:
        resp = requests.get(
            f'http://{share}:{SHARE_PORT}/api/folder',
            params={'path': path},
            timeout=5
        )
        if resp.status_code == 404:
            return redirect(url_for('serve_404'))
        resp.raise_for_status()
        return jsonify(resp.json())
    except requests.RequestException:
        try:
            return jsonify(resp.json()), resp.status_code
        except Exception:
            return jsonify({"error": "The share seems currently down."}), 500

@app.route('/api/download', methods=['GET'])
def download_file():
    path = request.args.get('path', '')
    share = request.args.get('share', 'public.pacman')

    if not validators.domain(share):
        return jsonify({"error": "Invalid share name."}), 400
    
    if (deny(share)):
        return jsonify({"error": f"Access to {share} is forbidden."}), 403

    try:
        with requests.get(
            f'http://{share}:{SHARE_PORT}/api/download',
            params={'path': path},
            timeout=10,
            stream=True
        ) as resp:
            if resp.status_code == 404:
                return redirect(url_for('serve_404'))
            resp.raise_for_status()
            headers = {}
            for key, value in resp.headers.items():
                if key.lower() in ['content-type', 'content-disposition', 'content-length']:
                    headers[key] = value
            return resp.raw.read(), resp.status_code, headers
    except Exception:
        return jsonify({"error": "The share seems currently down."}), 403

if __name__ == '__main__':
    app.run(host="0.0.0.0", debug=False, port=5000)