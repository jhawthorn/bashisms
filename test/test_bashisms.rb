# frozen_string_literal: true

require "test_helper"

class TestBashisms < Minitest::Test
  def test_that_it_has_a_version_number
    refute_nil ::Bashisms::VERSION
  end

  def test_random_returns_integer
    assert_kind_of Integer, $RANDOM
  end

  def test_random_in_range
    100.times do
      val = $RANDOM
      assert val >= 0 && val <= 32767, "Expected 0..32767, got #{val}"
    end
  end

  def test_random_varies
    values = Array.new(10) { $RANDOM }
    assert values.uniq.size > 1
  end

  def test_seconds_returns_integer
    assert_kind_of Integer, $SECONDS
  end

  def test_seconds_non_negative
    assert $SECONDS >= 0
  end

  def test_seconds_can_be_set
    $SECONDS = 1000
    assert $SECONDS >= 1000
  end

  def test_epochseconds
    assert_kind_of Integer, $EPOCHSECONDS
    assert $EPOCHSECONDS > 1_000_000_000
  end

  def test_epochrealtime
    assert_kind_of Float, $EPOCHREALTIME
    assert $EPOCHREALTIME > 1_000_000_000.0
  end

  def test_hostname
    assert_kind_of String, $HOSTNAME
    refute_empty $HOSTNAME
  end

  def test_ppid
    assert_kind_of Integer, $PPID
    assert_equal Process.ppid, $PPID
  end

  def test_uid
    assert_kind_of Integer, $UID
    assert_equal Process.uid, $UID
  end

  def test_euid
    assert_kind_of Integer, $EUID
    assert_equal Process.euid, $EUID
  end

  def test_bash_version
    assert_kind_of String, $BASH_VERSION
    assert_match(/release/, $BASH_VERSION)
  end

  def test_echo
    assert_output("hello\n") { echo "hello" }
  end

  def test_source
    f = Tempfile.new(["bashisms", ".rb"])
    f.write("$bashisms_source_test = 42")
    f.close
    source f.path
    assert_equal 42, $bashisms_source_test
  ensure
    f&.unlink
  end

  def test_export
    export "BASHISMS_TEST_VAR=hello"
    assert_equal "hello", ENV["BASHISMS_TEST_VAR"]
  ensure
    ENV.delete("BASHISMS_TEST_VAR")
  end

  def test_lineno
    assert_equal __LINE__, $LINENO
  end

  def test_ostype
    assert_kind_of String, $OSTYPE
    refute_empty $OSTYPE
  end

  def test_machtype
    assert_kind_of String, $MACHTYPE
    refute_empty $MACHTYPE
  end

  def test_columns
    assert_kind_of Integer, $COLUMNS
    assert $COLUMNS > 0
  end

  def test_lines
    assert_kind_of Integer, $LINES
    assert $LINES > 0
  end

  def test_ifs_aliases_field_separator
    old = $;
    old_verbose, $VERBOSE = $VERBOSE, nil
    $IFS = ","
    assert_equal ["a", "b", "c"], "a,b,c".split
    $IFS = old
  ensure
    $VERBOSE = old_verbose
  end

  def test_export_sets_global
    export "BASHISMS_GLOBAL_TEST=hello"
    assert_equal "hello", $BASHISMS_GLOBAL_TEST
    assert_equal "hello", ENV["BASHISMS_GLOBAL_TEST"]
  ensure
    ENV.delete("BASHISMS_GLOBAL_TEST")
  end

  def test_read
    $stdin = StringIO.new("hello world\n")
    read
    assert_equal "hello world", $REPLY
  ensure
    $stdin = STDIN
  end
end
