FROM ubuntu:22.04

EXPOSE 5000

RUN echo 'APT::Install-Suggests "0";' >> /etc/apt/apt.conf.d/00-docker
RUN echo 'APT::Install-Recommends "0";' >> /etc/apt/apt.conf.d/00-docker

RUN apt-get update \
    && apt-get install -y \
    curl \
    dnsutils \
    python3 \
    python3-pip

RUN pip3 install --no-cache-dir \
    flask \
    requests \
    gunicorn

RUN useradd -ms /bin/bash app
USER app

RUN mkdir -p /home/app/noshare
WORKDIR /home/app/noshare

# Copy the application files while preserving the directory structure
COPY --chown=app:app . /home/app/noshare/

RUN chmod +x wrapper.sh
CMD ["./wrapper.sh"]

# Launch with : docker run --rm -p 5000:5000 --dns 10.10.10.10 --add-host public.pacman:127.0.0.13 --add-host secret.pacman:127.0.0.1 noshare3
