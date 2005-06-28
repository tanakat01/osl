#! /usr/bin/env ruby

require '../pgm.rb'

161.upto(200) {|i|
  filename = "default-" + "%03d" % i + ".pnm"
  puts filename
  pnm = Pgm.create(filename)
  File.open(i.to_s + "s.pnm", "w+") {|f|
    f.puts(pnm.sub(100, 400, 1000, 1400))
  }
}
