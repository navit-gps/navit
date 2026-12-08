#!/bin/bash

set -e

release_keystore="${KEYSTORE:-}"
real_signing_requested=false
if [[ -n "${KEYSTORE:-}" || -n "${KEY:-}" ]]; then
  real_signing_requested=true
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
if [[ "$real_signing_requested" == true ]]; then
  if [[ ! -f "${release_keystore:-/nonexistent}" || -z "${KEY_ALIAS:-}" || -z "${STORE_PASS:-}" ]]; then
    echo "ERROR: signing credentials are only partially configured; a keystore file, KEY_ALIAS and STORE_PASS are all required. Refusing to fall back to a throwaway key." >&2
    exit 1
  fi
elif [[ -n "${GITHUB_ENV:-}" ]]; then
  ci_keystore="${RUNNER_TEMP:-/tmp}/navit-ci-keystore.jks"
  ci_alias="navit-ci"
  ci_pass="navit-ci"
  ci_key_bits="2048"
  ci_validity_days="3650"
  release_keystore="$ci_keystore"
  rm -f "$release_keystore"
  keytool -genkeypair -v \
    -keystore "$ci_keystore" \
    -alias "$ci_alias" \
    -keyalg RSA \
    -keysize "$ci_key_bits" \
    -validity "$ci_validity_days" \
    -storepass "$ci_pass" \
    -keypass "$ci_pass" \
    -dname "CN=Navit CI, OU=CI, O=Navit, L=Unknown, ST=Unknown, C=DE"
  {
    echo "KEYSTORE=$ci_keystore"
    echo "KEY_ALIAS=$ci_alias"
    echo "STORE_PASS=$ci_pass"
  } >> "$GITHUB_ENV"
fi
