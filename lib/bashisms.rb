# frozen_string_literal: true

require_relative "bashisms/version"
require "bashisms/bashisms"

module Bashisms
  class Error < StandardError; end
end

TOPLEVEL_BINDING.eval('ARGV.join("\x00") =~ /\A([^\x00]*)(?:\x00([^\x00]*)(?:\x00([^\x00]*)(?:\x00([^\x00]*)(?:\x00([^\x00]*)(?:\x00([^\x00]*)(?:\x00([^\x00]*)(?:\x00([^\x00]*)(?:\x00([^\x00]*))?)?)?)?)?)?)?)?\z/')

module Kernel
  def echo(*args)
    puts(*args)
  end

  def source(file)
    load(file)
  end

  def export(pair)
    key, value = pair.to_s.split("=", 2)
    ENV[key] = value
    Bashisms.set_global("$#{key}", value)
  end

  def read
    $REPLY = $stdin.gets&.chomp || ""
  end

  private :echo, :source, :export, :read
end
