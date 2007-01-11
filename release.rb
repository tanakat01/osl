#!/usr/bin/ruby

#
# This script makes a tarball to package (or release).
#

today = Time.new.strftime("%Y%m%d")
package = "libosl_0.3.0"
pwd = Dir.pwd

# 2. Make configure files

def mk_configure_files
  `cd test; ./makefile_generator.rb`
  `cp /usr/share/libtool/libtool.m4 acinclude.m4`
  Dir.glob("config/*.m4") do |f|
    next unless File.exists?(f)
    next if /ax_boost_/ =~ File.basename(f) # which are locally modified 
    `cp /usr/share/autoconf-archive/#{File.basename(f)} config/`
  end
  `./bootstrap`
end

mk_configure_files


# 3. Make documents

Dir.chdir "doc"
`nice doxygen`
`rm -rf html/*.dot html/*.md5`
Dir.chdir pwd


# 4. Make a source tarball without .svn
`svn export . ../#{package}+#{today}.orig`
Dir.chdir "../#{package}+#{today}.orig"
mk_configure_files
`rm -rf debian`
Dir.chdir ".."
`tar czvf #{package}+#{today}.orig.tar.gz #{package}+#{today}.orig`
Dir.chdir pwd

