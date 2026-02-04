FROM ubuntu:18.04

RUN apt-get -y update && apt-get install -y \
    autoconf \
    bison \
    flex \
    gcc \
    g++ \
    libprotobuf-dev \
    libnl-route-3-dev \
    libtool \
    make \
    pkg-config \
    protobuf-compiler \
    perl \
    git \
    && rm -rf /var/lib/apt/lists/*

RUN git clone -b 3.4 https://github.com/google/nsjail /nsjail
RUN cd /nsjail && make && mv /nsjail/nsjail /bin && rm -rf -- /nsjail

# RUN mkdir /jail
WORKDIR /app
COPY intro.pl .
COPY flag.txt .

CMD nsjail \
  -Ml --port 9000 \
  --user nobody \
  --group nogroup \
  -R /app/flag.txt \
  -R /app/intro.pl \
  -R /lib -R /lib64 -R /usr/lib \
  -R /usr/bin/perl \
  --chroot /app \
  -- /usr/bin/perl /app/intro.pl
