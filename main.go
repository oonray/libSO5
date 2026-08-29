package main

import (
  "log"
  "flag"
  "so5/srv"
)

var (
	srv *so5.NetServer = new(so5.NetServer)
	//srv *so5.NetServer = so5.NetServer.New()
)

func init(){
  flag.StringVar(&srv.Host,"lh","0.0.0.0","The local addr to listen to")
  flag.IntVar(&srv.Port,"lp",1080,"The local port to listen to")
}

func main(){
  err := srv.Listen()
  if(err != nil){
    log.Fatalf("ERROR: %s",err)
  }
}
