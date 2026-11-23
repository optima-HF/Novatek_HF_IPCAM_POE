#!/bin/bash
#$1  algorithm  pss   pkcs1v15
#$2  token
#$3  filename
#$4  out putfile
#
# Vault online sign (NT98533 / IPL_CUST), mirror new_yunshang signed_file.sh
#
# Firmware signing URL (SHA-256):
#   https://hfbaoserver.com:8200/v1/Novatek_Nt98533/sign/IPL_CUST/sha2-256
#
# Unseal (if sealed), once per Vault restart:
#   curl --insecure --request PUT \
#     --data '{"key":"<UNSEAL_KEY>"}' \
#     https://hfbaoserver.com:8200/v1/sys/unseal
#
# Usage:
#   ./signed_file.sh pkcs1v15 <vault_token> <infile> <outfile.signature>
#   ./signed_file.sh pss      <vault_token> <infile> <outfile.signature>

set -e

VAULT_ADDR="${VAULT_ADDR:-https://hfbaoserver.com:8200}"
VAULT_SIGN_URL="${VAULT_SIGN_URL:-${VAULT_ADDR}/v1/Novatek_Nt98533/sign/IPL_CUST/sha2-256}"

algorithm=$1
token=$2
infile=$3
outfile=$4

if [ -z "${algorithm}" ] || [ -z "${token}" ] || [ -z "${infile}" ] || [ -z "${outfile}" ]; then
	echo -e "\e[31musage: $0 <pss|pkcs1v15> <token> <infile> <outfile>\e[0m"
	exit 1
fi

if [ ! -f "${infile}" ]; then
	echo -e "\e[31minput file not found: ${infile}\e[0m"
	exit 1
fi

# Optional auto-unseal when VAULT_UNSEAL_KEY is exported by the caller
if [ -n "${VAULT_UNSEAL_KEY:-}" ]; then
	curl --insecure --silent --request PUT \
		--data "{\"key\":\"${VAULT_UNSEAL_KEY}\"}" \
		"${VAULT_ADDR}/v1/sys/unseal" >/dev/null || true
fi

sha256_result=$(openssl dgst -sha256 -binary "${infile}" | base64)
echo "algorithm:${algorithm}  token:***  sha256Data:${sha256_result}  output:${outfile}"

data="{\"input\":\"${sha256_result}\",\"hash_algorithm\":\"sha2-256\",\"signature_algorithm\":\"${algorithm}\",\"key_version\":0,\"prehashed\":true,\"salt_length\":\"hash\"}"
echo "data:${data}"

rm -f tmp.txt "${outfile}"

curl --insecure --silent \
	--request POST -H "x-vault-token: ${token}" \
	--data "${data}" \
	"${VAULT_SIGN_URL}" > tmp.txt

echo "=============="
cat tmp.txt
echo "=============="

if ! jq -e '.data.signature' tmp.txt >/dev/null; then
	echo -e "\e[31mNo signature data in tmp.txt. Check token / seal status / URL!!!\e[0m"
	exit 1
fi

jq -r '.data.signature' tmp.txt | cut -d: -f3 | base64 -d > "${outfile}"

if [ ! -s "${outfile}" ]; then
	echo -e "\e[31msignature file empty: ${outfile}\e[0m"
	exit 1
fi

echo "signed ok: ${outfile} ($(wc -c < "${outfile}") bytes)"

#验签 (local, if pubkey present next to caller)
# openssl dgst -sha256 -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:32 -verify _public.pem -signature testout.sign extracted.bin
# openssl dgst -sha256 -verify _public.pem -signature testout.sign extracted.bin
