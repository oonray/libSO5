package logger

import (
	"fmt"
	"log"
	"os"
	"reflect"
	"runtime"
)

var (
  Info *Logger = ignoreErr("","", NewInfo)
  Success *Logger = ignoreErr("","",NewSuccess)
  Debug *Logger = ignoreErr("","",NewDebug)
  Err *Logger = ignoreErr("","",NewError)
)

type Logger struct {
  Log *log.Logger
  Path string
  File *os.File
}

func New(path string, file string, prefix string) (*Logger, error) {
  if path == "" { return nil, fmt.Errorf("Could not create logger: No path") }
  if file == "" { return nil, fmt.Errorf("Could not create logger: No file") }
  if prefix == "" { return nil, fmt.Errorf("Could not create logger: No prefix") }

  var err error

  lg := new(Logger)
  lg.Path = fmt.Sprintf("%s%s%s",path,os.PathSeparator,file)

  lg.File, err = os.OpenFile(lg.Path, os.O_CREATE | os.O_WRONLY | os.O_APPEND, 0666)
  if err != nil { return nil,err }

  lg.Log = log.New(lg.File,prefix,log.Ldate|log.Ltime|log.Llongfile)
  return lg , err
}


func (L *Logger) Printf(format string, v ...any){
  L.Log.Output(2, fmt.Sprintf(format, v ...))
}

func ignoreErr(path string, file string, ignored func(string,string) (*Logger, error) ) (*Logger) {
  lg, err := ignored(path, file)

  if(err!=nil){
    log.Fatalf("Could not create default %s :%s",runtime.FuncForPC(reflect.ValueOf(ignored).Pointer()).Name(), err)
    return nil
  }
  return lg
}

func NewInfo(path string, file string) (*Logger, error) {
  if path == "" { path="/dev" }
  if file == "" { file="stdout"}
  return New(path, file,"\033[35m[INFO\033[0m")
}

func NewSuccess(path string, file string) (*Logger, error) {
  if path == "" { path="/dev" }
  if file == "" { file="stdout"}
  return New(path, file,"\033[31m[SUCCESS\033[0mf")
}

func NewError(path string, file string) (*Logger, error) {
  if path == "" { path="/dev" }
  if file == "" { file="stderr"}
  return New(path, file,"\033[31m[ERROR\033[0m")
}

func NewDebug(path string, file string) (*Logger, error) {
  if path == "" { path="." }
  if file == "" { file="debug"}
  return New(path, file,"\033[36m[DEBUG\033[0m")
}
