FROM python:3.9-slim

WORKDIR /app

COPY app.py .
COPY index.html .
COPY index.css .
COPY index.js .
COPY robots.txt .
COPY notes/ notes/
COPY assets/ assets/

RUN pip install flask gunicorn

EXPOSE 5000

CMD ["gunicorn", "--bind", "0.0.0.0:5000", "app:app"]
