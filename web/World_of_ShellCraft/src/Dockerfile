FROM php:7.4-apache

# Install required packages and PHP extensions
RUN apt-get update && apt-get install -y \
    unzip \
    && docker-php-ext-install pdo pdo_mysql

# Set working directory
WORKDIR /var/www/html

COPY 000-default.conf /etc/apache2/sites-available/000-default.conf

# Copy project dir : css, php
COPY css /var/www/html/css
COPY php /var/www/html/
COPY robots.txt /var/www/html/robots.txt
COPY favicon.ico /var/www/html/favicon.ico

# Avatars directory + .htaccess that forces the RCE wrapper
COPY avatars /var/www/html/avatars
RUN mkdir -p /var/www/html/data
RUN chmod 777 /var/www/html/avatars /var/www/html/data

# Enable Apache mod_rewrite
RUN a2enmod rewrite

# Expose port 80
EXPOSE 80
