#!/bin/bash

# Générer un mot de passe aléatoire pour l'administrateur LDAP
# Ici admin !!!! A changer !!!!!
LDAP_ADMIN_PASSWORD=$(slappasswd -s "admin05461afafafgds")

# Afficher le mot de passe généré dans la console
echo "LDAP Admin Password: $LDAP_ADMIN_PASSWORD"

# Remplacer le mot de passe dans slapd.conf
sed -i "s|{{LDAP_ADMIN_PASSWORD}}|$LDAP_ADMIN_PASSWORD|g" /etc/ldap/slapd.conf

# Démarrer slapd en arrière-plan
slapd -d 0 -f /etc/ldap/slapd.conf -h "ldap:/// ldapi:///" &

# wait for slapd to start
sleep 5

ldapadd -x -D "cn=admin,dc=example,dc=com" -w admin05461afafafgds -f /etc/ldap/schema/ldif_custom/base.ldif

# Démarrer Apache en arrière-plan
apache2ctl -D FOREGROUND