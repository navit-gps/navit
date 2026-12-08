#!/bin/bash

set -e

release_keystore="${KEYSTORE:-}"
release_signing_requested=false
if [[ -n "${KEYSTORE:-}" || -n "${KEY:-}" ]]; then
  release_signing_requested=true
fi

if [[ -n "${GOOGLE_KEY:-}" ]]; then
  echo "$GOOGLE_KEY" | base64 -d > key.json
fi
if [[ -n "${KEY:-}" ]]; then
  wget "https://github.com/navit-gps/infrastructure-blackbox/raw/master/keyrings/keystore.gpg"
  openssl aes-256-cbc -d -in keystore.gpg -md md5 -k "$KEY" > keystore
  keytool -importkeystore -srcstorepass "$STORE_PASS" -deststorepass "$STORE_PASS" -srckeystore keystore -destkeystore ~/.keystore -deststoretype pkcs12
  rm keystore.gpg keystore
  release_keystore="$HOME/.keystore"
  if [[ -n "${GITHUB_ENV:-}" ]]; then
    echo "KEYSTORE=$release_keystore" >> "$GITHUB_ENV"
  fi
fi
if [[ "$release_signing_requested" == true ]]; then
  if [[ ! -f "${release_keystore:-/nonexistent}" || -z "${KEY_ALIAS:-}" || -z "${STORE_PASS:-}" ]]; then
    echo "ERROR: signing credentials are only partially configured; a keystore file, KEY_ALIAS and STORE_PASS are all required." >&2
    exit 1
  fi
fi
