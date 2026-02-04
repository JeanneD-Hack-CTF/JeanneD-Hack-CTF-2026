from flask import Flask, render_template, send_file, send_from_directory, request, jsonify
import os

app = Flask(__name__, template_folder='.', static_folder='assets')

@app.route('/')
def index():
    return render_template('index.html')

@app.route('/<path:filename>')
def serve_files(filename):
    if filename in ['index.css', 'index.js']:
        return send_from_directory('.', filename)
    return send_from_directory('assets', filename)

@app.route('/assets/<path:filename>')
def serve_assets(filename):
    return send_from_directory('assets', filename)

@app.route('/robots.txt')
def robots():
    try:
        return send_file('robots.txt')
    except FileNotFoundError:
        return 'User-agent: *\nDisallow: /'

@app.route('/1337_n0t3s/')
def list_notes():
    try:
        files = os.listdir('notes')
        html = '<ul>'
        for file in sorted(files):
            html += f'<li><a href="/1337_n0t3s/{file}">{file}</a></li>'
        html += '</ul>'
        return html
    except FileNotFoundError:
        return 'Notes directory not found', 404

@app.route('/1337_n0t3s/<path:filename>')
def serve_notes(filename):
    return send_from_directory('notes', filename)

@app.route('/result', methods=['POST'])
def result():
    data = request.get_json()
    if data and data.get('game') == 'fail':
        return "haha you su*k"
    if data and data.get('game') == 'win':
        return jsonify({'answer': 'wow ;-; Here is the flag : JDHACK{w3L0me_t0_th3_JungL3}'})
    return jsonify({'error': 'Invalid request'}), 400

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=False)
