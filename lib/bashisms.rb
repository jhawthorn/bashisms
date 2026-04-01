# frozen_string_literal: true

require_relative "bashisms/version"
require "bashisms/bashisms"

module Bashisms
  class Error < StandardError; end
end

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
  end

  private :echo, :source, :export
end
