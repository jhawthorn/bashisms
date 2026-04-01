# Bashisms

Bash-style global variables and builtins for Ruby.

```ruby
gem "bashisms"
```

## safe_sleep

Finally we're able to implement the venerable [`safe_sleep.sh`](https://github.com/actions/runner/blob/af6c8e6eddef233fdef862c1287d9b013c8aabff/src/Misc/layoutroot/safe_sleep.sh) in Ruby:

```bash
#!/bin/bash
SECONDS=0
while [[ $SECONDS != $1 ]]; do
    :
done
```

Now in Ruby, thanks to bashisms:

```ruby
require "bashisms"

def safe_sleep n
  $SECONDS = 0
  while $SECONDS != n
  end
end
```

## Variables

```ruby
require "bashisms"

$RANDOM    # => 16838
$RANDOM    # => 4592

$SECONDS   # => 0
sleep 2
$SECONDS   # => 2
$SECONDS = 100
$SECONDS   # => 100

$EPOCHSECONDS  # => 1739404800
$EPOCHREALTIME  # => 1739404800.123456

$LINENO    # => 14

$HOSTNAME  # => "myhost"
$OSTYPE    # => "Linux"
$MACHTYPE  # => "x86_64"
$PPID      # => 1234
$UID       # => 1000
$EUID      # => 1000

$BASH_VERSION  # => "4.1.2026(4.1.0)-release (ruby)"

$IFS = ","
"a,b,c".split  # => ["a", "b", "c"]

$COLUMNS   # => 120
$LINES     # => 40
```

## Builtins

```ruby
echo "hello world"

source "./config.rb"

export "FOO=bar"
ENV["FOO"]  # => "bar"
```

## License

MIT
