FROM php:7.4-apache

ENV DEBIAN_FRONTEND=noninteractive

# Install required packages and PHP extensions
RUN apt-get update && apt-get install -y \
    unzip nano libldap2-dev \ 
    && apt-get install -y --no-install-recommends \
    slapd ldap-utils \ 
    && docker-php-ext-install pdo pdo_mysql \
    && docker-php-ext-install ldap \
    && docker-php-ext-configure ldap --with-libdir=lib/x86_64-linux-gnu/

# Copy slapd.conf
COPY /ldap/slapd.conf /etc/ldap/slapd.conf

RUN service slapd start

# # Test slapd.conf
RUN slaptest -f /etc/ldap/slapd.conf -F /etc/ldap/slapd.d -u

#     # Add LDAP schemas
RUN mkdir /etc/ldap/schema/ldif_custom
COPY /ldap/*.ldif /etc/ldap/schema/ldif_custom/

# Add LDAP schemas
# RUN ldapadd -Y EXTERNAL -H ldapi:/// -f /etc/ldap/schema/ldif_custom/base.ldif

# Configurer OpenLDAP
# RUN slapd -h "ldap:/// ldapi:///" -u openldap -g openldap -d0

# Ajouter le fichier de configuration LDAP
COPY /ldap/ldap-config.ldif /etc/ldap/slapd.d/

# Copy LDIF file with initial configuration
COPY /ldap/initial.ldif /initial.ldif

# Ajouter le script de démarrage
COPY /ldap/start.sh /usr/local/bin/start.sh
RUN chmod +x /usr/local/bin/start.sh

# Install Composer
COPY --from=composer:latest /usr/bin/composer /usr/bin/composer

# Set working directory
WORKDIR /var/www/html

# Copy project files execpt flag.txt
COPY flag.txt /etc/flag_jeannedhack.txt

# Copy project dir : css, img, php
COPY css /var/www/html/css
COPY img /var/www/html/img
COPY php /var/www/html/
COPY robots.txt /var/www/html/robots.txt
COPY favicon.ico /var/www/html/favicon.ico
COPY composer.json /var/www/html/composer.json
COPY admin_php /var/www/html/admin/adafg541/

# Install dependenciess
RUN composer install

# Enable Apache mod_rewrite
RUN a2enmod rewrite

# Exposer le port 80 pour Apache et le port 389 pour LDAP
EXPOSE 80

# Définir le script de démarrage
CMD ["/usr/local/bin/start.sh"]
