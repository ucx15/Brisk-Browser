$targetname = "BriskBrowser"

$src_parent = "Src"
$src_child_dirs = @("App", "Engine", "HTML", "Platform", "Utils", "UI")

$inter_parent = "Inter"
$build_parent = "Build"


$include_dir_default = "Include"
$include_libs = "Libs/SDL3/include"
$lib_dir = "Libs/SDL3/lib"

$c_flags = "-Wall", "-Wextra", "-std=c++23"
$linker_flags = "-lSDL3"
# $linker_flags = $null
# # $perf_flags = "-O2"
$perf_flags = $null



# ---- Script ----

function setup_inter_dirs {
    param($dir, $sub_dirs)
    if (!(Test-Path $dir)) {
        New-Item -ItemType Directory $dir
    }
    foreach ($subdir in $sub_dirs) {
        if (!(Test-Path "$dir/$subdir")) {
            New-Item -ItemType Directory "$dir/$subdir"
        }
    }
}

function clear-inter {
    param ($dest)

    Remove-Item -Recurse -Force $dest/*.o
    Remove-Item -Force $dest/$*.exe
}


function compile_dir {
    param($src_dir, $include_dir, $obj_dir, $build_change=$false)
    $src_files = @()

    Get-ChildItem -Recurse -Path $src_dir -Filter "*.cpp" | ForEach-Object {
        $src_files += $_.FullName
    }
    
    Write-Host "Compiling '$src_dir'"
    if ($src_files.Count -lt 1) {
        Write-Host "  No source file found..."
        return $true;
    }

    $is_compiled = $true

    foreach ($file in $src_files) {    
        $relative_path = $file.Replace((Get-Location).Path + "\", "")       # for Logging
        $base_name = [System.IO.Path]::GetFileNameWithoutExtension($file)   # for saving obj file 
        $obj_file = "$obj_dir/${base_name}.o"

        # Check if needs to be recompiled
        $modifyCondition = $true

        if (($build_change -eq $true) -and (Test-Path $obj_file) ) {
            
            $targetModifiedDate = (Get-Item $obj_file).LastWriteTime
            $sourceModifiedDate = (Get-Item $file).LastWriteTime

            $modifyCondition = $sourceModifiedDate -gt $targetModifiedDate

            # Check corresponding header file if it exists
            $header_file = $file.Replace(".cpp", ".hpp")
            if (Test-Path $header_file) {
                $headerModifiedDate = (Get-Item $header_file).LastWriteTime
                $modifyCondition = $modifyCondition -or ($headerModifiedDate -gt $targetModifiedDate)
            }
        }


        $check = $true
        if ($modifyCondition -eq $true) {
            Write-Host "  $relative_path"
            # Remove-Item -Force $obj_file

            g++ $c_flags $perf_flags -I $include_dir_default -I $include_libs -o $obj_file -c $file
            $check = $?
        }

        if (! $check) {
            $is_compiled = $false
        }
    }

    return $is_compiled;
}

function link_app {
    Write-Host "`n-- Linking --"

    $object_files = @(Get-ChildItem -Path $inter_parent -Recurse -Filter "*.o" | ForEach-Object { $_.FullName })
    if ($object_files.Count -lt 1) {
        Write-Error "No object files found to link."
        return $false
    }

    g++ $object_files -o $build_parent/"$targetname.exe" -L $lib_dir $linker_flags
    $out = $?
    
    if (! $out) {
        Write-Error "Couldn't LINK..."
    }

    return $out;    
}


function build_dir {
    param($dir)
    Write-Host "-- Building '$dir' --";

    $compile_status = compile_dir -src_dir "$src_parent/$dir" -obj_dir "$inter_parent/$dir"

    if (!$compile_status) {
        return $false;
    }

    return link_app;
}

function build-all {
    Write-Host "-- Building ALL --";

    $out = $true;
    foreach ($dir in $src_child_dirs) {
        Write-Host "`n$dir"
        $tmp_res = compile_dir -src_dir "$src_parent/$dir" -obj_dir "$inter_parent/$dir"
        if (!$tmp_res) {
            $out = $false
        }
    }

    if (!$out) {
        return $false;
    }
    return link_app;
}

# TODO: To be implemented
function build-change {
    Write-Host "-- Building changed --";

    $out = $true;
    foreach ($dir in $src_child_dirs) {
        Write-Host "`n$dir"
        $tmp_res = compile_dir -src_dir "$src_parent/$dir" -obj_dir "$inter_parent/$dir" -build_change $true
        
        if (!$tmp_res) {
            $out = $false
        }
    }

    if ($out -eq $false) {
        return $false;
    }
    return link_app

}


# ---- FLOW ----
setup_inter_dirs -dir $inter_parent -sub_dirs $src_child_dirs

if ($args.Count -lt 1) {
    Write-Error "No target provided to build, Exiting..."
    Write-Output "  Targets are:  all, change, run, $src_child_dirs"
    exit 1
}

$buildTarget = $args[0]
$buildStatus = $true

if ($buildTarget -cin $src_child_dirs) {
    $buildStatus = (build_dir -dir $buildTarget)
}
elseif ($buildTarget -eq "all") {
    $buildStatus = build-all
}
elseif ($buildTarget -eq "change") {
    $buildStatus = build-change
}
elseif ($buildTarget -eq "run") {
    $buildStatus = $true
}
else {
    Write-Error "'$buildTarget' is not a valid target name, Exiting..."; exit 1 
}


if ($buildStatus -eq $false) {
    Write-Error "Failed build for '$buildTarget', Exiting..."; exit 1;
}
else {
    Write-Output "Build Success"
    Write-Output "------------------------"
    Remove-Item -Force "./$targetname.exe"
    Copy-Item "$build_parent/$targetname.exe" "./"
    & ./$targetname ./index.html
}
