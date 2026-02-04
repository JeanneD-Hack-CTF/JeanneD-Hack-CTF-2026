FROM nginx:alpine

# Copy static file 
COPY index.html style.css wsClient.js game.js /usr/share/nginx/html
COPY textures /usr/share/nginx/html/textures

# Copy nginx configuration
COPY nginx.conf /etc/nginx/conf.d/default.conf

# Expose port
EXPOSE 80

# Start nginx
CMD ["nginx", "-g", "daemon off;"]
