FROM php:8.2-apache

# Enable Apache mod_rewrite
RUN a2enmod rewrite

# Set working directory
WORKDIR /var/www/html

# Copy application files
COPY index.html /var/www/html/
COPY api.php /var/www/html/
COPY pokemon.php /var/www/html/
COPY flag-58b18554-6221-4ea3-9db8-b520dffd94c4.php /var/www/html/
COPY .htaccess /var/www/html/
COPY assets/ /var/www/html/assets/

# Set proper permissions
RUN chown -R www-data:www-data /var/www/html && \
    chmod -R 755 /var/www/html

# Expose port 80
EXPOSE 80

# Apache will start automatically
CMD ["apache2-foreground"]
