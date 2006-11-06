#!/usr/bin/env ruby
require 'find'
require 'pathname'

class FileFactory
  EXCEPT_FILES = %w!dfpnntesukiNopass.t.cc idNtesukiRecord.t.cc idNtesukiResult.t.cc idNtesukiTable.t.cc idntesuki.t.cc testOne.cc testAll.cc!
  
  
  class << self
    def create(path)
      return nil if EXCEPT_FILES.include?(File.basename(path))
      
      case File.basename(path)
      when /\.t\.cc$/
        if /^mt.*\.t/ =~ File.basename(path)
          return TestMtFile.new(path)
        elsif /^progressMt.*\.t/ =~ File.basename(path)
          return TestMtFile.new(path)
        else
          return TestFile.new(path)
        end
      when /\.h$/, /\.cc$/
        return TestSourceFile.new(path)
      else return nil
      end
    end
  end

end

class TestAbstractFile
  attr_reader :file

  def initialize(file)
    @file = file
  end

  def basename
    File.basename(@file)
  end
end

class TestFile < TestAbstractFile
  def basename_without_extension
    File.basename(@file, ".t.cc")
  end

  def output_exe
    basename_without_extension + ".t"
  end

  def output_exe_bar
    output_exe.gsub(/[\.\-]/, "_")
  end

  def gdb_exe
    output_exe + ".gdb"
  end

  def gdb_exe_bar
    gdb_exe.gsub(/[\.\-]/, "_")
  end

  def make_exe
    <<EOF
#{output_exe_bar}_SOURCES  = #{basename}
#{output_exe_bar}_CXXFLAGS = $(AM_CXXFLAGS) -g -O0
#{output_exe_bar}_LDADD    = $(top_builddir)/test/common/libtestOne.la $(LDADD)
EOF
  end

  def make_gdb
    <<EOF
#{gdb_exe_bar}_SOURCES  = #{basename}
#{gdb_exe_bar}_CXXFLAGS = $(AM_CXXFLAGS) -g -O0
#{gdb_exe_bar}_LDADD    = $(top_builddir)/test/common/libtestOne.la $(LDADD)
EOF
  end
end

# mt%t.t or progressMt%t.t
class TestMtFile < TestFile
  def make_exe
    <<EOF
#{output_exe_bar}_SOURCES  = #{basename}
#{output_exe_bar}_CXXFLAGS = -I$(top_srcdir)/test/search $(AM_CXXFLAGS) -g -O0
#{output_exe_bar}_LDADD    = $(top_builddir)/test/search/libsearch.la $(top_builddir)/test/common/libtestOne.la $(LDADD)
EOF
  end

  def make_gdb
    <<EOF
#{gdb_exe_bar}_SOURCES  = #{basename}
#{gdb_exe_bar}_CXXFLAGS = -I$(top_srcdir)/test/search $(AM_CXXFLAGS) -g -O0
#{gdb_exe_bar}_LDADD    = $(top_builddir)/test/search/libsearch.la $(top_builddir)/test/common/libtestOne.la $(LDADD)
EOF
  end
end


class TestSourceFile < TestAbstractFile
end


class TestDir
  attr_reader :dir, :children
  attr_accessor :parent
  
  def initialize(dir)
    @dir = dir
    @files = []
    @children = []
    @parent = nil
  end

  def add(file)
    @files << file
  end

  def add_child(dir)
    @children << dir
    dir.parent = self
  end

  def root?
    @parent == nil
  end

  def each(all=false)
    @files.each do |f|
      next if f.kind_of? TestSourceFile
      yield f
    end              
    if all
      @children.each do |d|
        d.each(all) do |f|
          yield f
        end
      end
    end
  end

  def each_with_source_files(all=false)
    @files.each do |f|
      yield f
    end
    if all
      @children.each do |d|
        d.each_with_source_files(all) do |f|
          yield f
        end
      end
    end
  end

  def basename
    File.basename(@dir)
  end

  def programs
    files = []
    each do |f|
      files << f.output_exe << f.gdb_exe
    end

    sources = ""
    sources += @files.collect do |f|
      f.basename
    end.join(" ")

    sublibs = ""
    sublibs += subdirs.collect do |d|
      "%s/lib%s.la" % [d.basename, d.basename]
    end.join(" ")

    <<EOF
check_PROGRAMS         = #{files.join(" ")}
## noinst_LTLIBRARIES     = lib#{basename}.la
## lib#{basename}_la_LIBADD   = #{sublibs}
## lib#{basename}_la_SOURCES  = #{sources}
## lib#{basename}_la_CXXFLAGS = $(AM_CXXFLAGS) -g -O0
EOF
  end

  def to_s
    @dir
  end

  private
  
  def subdirs
    result = []
    Pathname.new(@dir).children.each do |path|
      next if /^\./ =~ path.basename
      result << TestDir.new(path.to_s) if path.directory?
    end
    result
  end
end

def testAll(dir)
  root_path = Pathname.new(dir.dir)
  srcs = []
  dir.each_with_source_files(true) do |f|
    path = Pathname.new(f.file)
    relative_path = path.relative_path_from(root_path)
    srcs << relative_path.to_s
  end
  open("#{dir.to_s}/#{dir.basename}.am", "a") do |f|    
    f.puts <<EOF
check_PROGRAMS    += testAll
testAll_CXXFLAGS   = $(AM_CXXFLAGS)
testAll_LDADD      = $(LDADD)
testAll_SOURCES    = testAll.cc #{srcs.join(" ")}
EOF
  end
end

def testSearch(dir)
  include_dir = ["search", "checkmate", "game_playing"]
  root_path = Pathname.new(dir.dir)
  srcs = []
  dir.each(true) do |f|
    path = Pathname.new(f.file)
    relative_path = path.relative_path_from(root_path)
    srcs << relative_path.to_s
  end
  open("#{dir.to_s}/#{dir.basename}.am", "a") do |f|    
    f.puts <<EOF
check_PROGRAMS    += testSearch
testSearch_CXXFLAGS   = $(AM_CXXFLAGS)
LDADD = $(top_builddir)/lib/libosl.la \\
        $(top_builddir)/lib/libosl_tcmalloc.la \\
        $(CPPUNIT_LIBS)
testSearch_SOURCES = testAll.cc #{srcs.join(" ")}
EOF
  end
end

def write_dir(dir)
  open("#{dir.to_s}/#{dir.basename}.am", "w") do |f|    
    f.puts "# This file was generated by #{$0}"
    f.puts <<EOF
LDADD = $(top_builddir)/lib/libosl.la \\
        $(top_builddir)/lib/libosl_tcmalloc.la \\
        $(CPPUNIT_LIBS)
AM_CXXFLAGS = -I. -I$(top_srcdir)/include \\
  -DOSL_HOME=\\"@prefix@/share/@PACKAGE@\\" \\
  -DOSL_DATADIR=\\"@prefix@/share/@PACKAGE@/data/\\" \\
  -DCSAFILES=\\"@prefix@/share/@PACKAGE@/data/kifdat/\\" \\
  $(CPPUNIT_CFLAGS) $(CUSTOM_FLAGS) 
EOF
    f.puts
    f.puts dir.programs
    dir.each do |testfile|
      f.puts
      f.puts testfile.make_exe
      f.puts testfile.make_gdb
    end
  end
end

def find_file(dir, path)
  obj = FileFactory::create(path)
  dir.add(obj) if obj
end

def find_directory(node)
  Dir.foreach(node.dir) do |dirname|
    path = File.join(node.dir, dirname)
    next if /^\./ =~ File.basename(path)
    if FileTest.directory?(path)
      dir = TestDir.new(path)
      node.add_child(dir)
      find_directory(dir)
    else
      find_file(node, path)
    end
  end
  write_dir(node)
end

def main
  root = TestDir.new(Dir.pwd)
  find_directory(root)
  testAll(root)
end

if __FILE__ == $0
  main
end
