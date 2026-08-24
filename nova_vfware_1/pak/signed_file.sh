
#$1  algorithm  pss   pkcs1v15
#$2  token
#$3  filename
#$4  out putfile

# login:
# curl   --insecure  --request POST  --data '{"password": "sworix"}'  http://3.111.80.180:8200/v1/auth/userpass/login/sworix  | jq -r '.auth.client_token'
# token_test=$2
# token_test=$(curl   --insecure  --request POST  --data '{"password": "sworix"}'  http://3.111.80.180:8200/v1/auth/userpass/login/sworix  | jq -r '.auth.client_token')
# echo token_test:$token_test
sha256Data=$3	 
sha256_result=$(cat "$sha256Data" | openssl dgst -sha256 -binary | base64)
#sha256_result=$(cat dd|base64)

algorithm=$1
token=$2
token=$(curl   --insecure  --request POST  --data '{"password": "sworix"}'  http://3.111.80.180:8200/v1/auth/userpass/login/sworix  | jq -r '.auth.client_token')
sha256Data=$sha256_result
echo algorithm:$algorithm   token:$token sha256Data:$sha256Data  output:$4
data='{"input":"'$sha256Data'","hash_algorithm":"sha2-256","signature_algorithm":"'$algorithm'","key_version":0,"prehashed":true,"salt_length":"hash"}'
echo data:$data
rm tmp.txt  $4

curl \
       --request POST -H "x-vault-token: ${token}"  \
    --data $data \
    http://3.111.80.180:8200/v1/sworix-cx/sign/sworix-ipc-3918 > tmp.txt
echo "=============="
cat 	tmp.txt
echo "=============="
jq -e '.data.signature' tmp.txt > /dev/null
if [ $? != 0 ]; then
    echo -e "\e[31mNo signature data  in tmp.txt.Please check if the token has expired!!!\e[0m"
    exit 1
fi
cat 	tmp.txt | jq -r '.data.signature'   | cut -d: -f3   | base64 -d >  $4	

#req
#  ./signed_file.sh   pss  s.Vyq4in9OnuysaYK3tzKCVDX0     extracted.bin  testout.sign
#  ./signed_file.sh   pkcs1v15  s.K7t11qsWt4x3X4bapo0rjseM     extracted.bin  testout.sign



# verify signature
# openssl dgst -sha256 -sigopt rsa_padding_mode:pss -sigopt rsa_pss_saltlen:32 -verify _public.pem -signature testout.sign extracted.bin
# openssl dgst -sha256   -verify _public.pem     -signature testout.sign extracted.bin 