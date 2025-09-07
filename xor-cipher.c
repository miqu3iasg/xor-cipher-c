#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_LENGTH 1024

void xor_cipher(char *input, char *output, size_t length, char *key)
{
  size_t key_len = strlen(key);

  if (key_len == 0)
  {
    fprintf(stderr, "Key must not be empty\n");
    output[0] = '\0';
    return;
  }

  for (size_t i = 0; i < length; i++)
  {
    output[i] = input[i] ^ key[i % key_len];
  }

  output[length] = '\0';
}

int hex_to_bytes(char *hex, unsigned char *bytes)
{
  size_t len = strlen(hex);

  if (len % 2 != 0)
  {
    fprintf(stderr, "Invalid hex string\n");
    return -1;
  }

  size_t final_len = len / 2;

  for (size_t i = 0; i < final_len; i++)
  {
    if (sscanf(hex + 2 * i, "%2hhx", &bytes[i]) != 1)
    {
      fprintf(stderr, "Invalid hex character\n");
      return -1;
    }
  }

  return (int)final_len;
}

int main(int argc, char *argv[])
{
  if (argc < 4)
  {
    printf("Usage: %s [-e | -d] <key> <message>\n", argv[0]);
    printf("  -e: Encrypt\n");
    printf("  -d: Decrypt\n");
    printf("  <key>: String key value (e.g., P)\n");
    printf("  <message>: The message to process (quote if it contains spaces)\n");
    return 1;
  }

  char mode = argv[1][1];

  if (argv[1][0] != '-' || (mode != 'e' && mode != 'd'))
  {
    fprintf(stderr, "Invalid mode. Use -e for encrypt or -d for decrypt.\n");
    return 1;
  }

  char *key = argv[2];

  if (strlen(key) == 0)
  {
    fprintf(stderr, "Key must not be empty\n");
    return 1;
  }

  char input[MAX_MESSAGE_LENGTH] = {0};

  size_t input_len = 0;

  for (int i = 3; i < argc; i++)
  {
    size_t n = snprintf(
        input + input_len,
        MAX_MESSAGE_LENGTH - input_len,
        "%s%s",
        argv[i],
        (i < argc - 1) ? " " : "");

    if (n >= MAX_MESSAGE_LENGTH - input_len)
    {
      fprintf(stderr, "Input too long\n");
      return 1;
    }

    input_len += n;
  }

  char output[MAX_MESSAGE_LENGTH];

  if (mode == 'e')
  {
    xor_cipher(input, output, input_len, key);

    printf("Encrypted: ");

    for (size_t i = 0; i < input_len; i++)
    {
      printf("%02X", (unsigned char)output[i]);
    }
    printf("\n");
  }
  else
  {
    unsigned char encrypted[MAX_MESSAGE_LENGTH];

    int encrypted_len = hex_to_bytes(input, encrypted);

    if (encrypted_len < 0)
    {
      return 1;
    }

    xor_cipher((char *)encrypted, output, (size_t)encrypted_len, key);

    printf("Decrypted: %s\n", output);
  }

  return 0;
}